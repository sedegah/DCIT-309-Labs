#include <Servo.h>

#define PIN_RED 8
#define PIN_YELLOW 9
#define PIN_GREEN 10

#define PIN_BTN_VEHICLE 2
#define PIN_BTN_EMERGENCY 4
#define PIN_PED 3

#define PIN_LDR A0
#define PIN_STREETLIGHT 6
#define PIN_BUZZER 11
#define PIN_SERVO 5

#define DUR_RED 5000
#define DUR_GREEN 5000
#define DUR_YELLOW 2000
#define DUR_EXTENSION 5000
#define DUR_PEDESTRIAN 5000

#define GATE_CLOSED 0
#define GATE_OPEN 90
#define LDR_THRESHOLD 500

enum TrafficState {
STATE_RED,
STATE_GREEN,
STATE_YELLOW,
STATE_PEDESTRIAN,
STATE_EMERGENCY,
STATE_FAULT
};

TrafficState currentState = STATE_RED;
Servo barrierGate;

unsigned long stateStartTime = 0;
bool greenExtended = false;
bool pedestrianRequest = false;

void setup() {
pinMode(PIN_RED, OUTPUT);
pinMode(PIN_YELLOW, OUTPUT);
pinMode(PIN_GREEN, OUTPUT);
pinMode(PIN_STREETLIGHT, OUTPUT);
pinMode(PIN_BUZZER, OUTPUT);

pinMode(PIN_BTN_VEHICLE, INPUT_PULLUP);
pinMode(PIN_BTN_EMERGENCY, INPUT_PULLUP);
pinMode(PIN_PED, INPUT_PULLUP);

barrierGate.attach(PIN_SERVO);
Serial.begin(9600);

activateState(STATE_RED);
}

void activateState(TrafficState s) {
digitalWrite(PIN_RED, LOW);
digitalWrite(PIN_YELLOW, LOW);
digitalWrite(PIN_GREEN, LOW);
noTone(PIN_BUZZER);

currentState = s;
stateStartTime = millis();

switch (s) {
case STATE_RED:
digitalWrite(PIN_RED, HIGH);
barrierGate.write(GATE_CLOSED);
greenExtended = false;
break;

case STATE_GREEN:
  digitalWrite(PIN_GREEN, HIGH);
  barrierGate.write(GATE_OPEN);
  break;

case STATE_YELLOW:
  digitalWrite(PIN_YELLOW, HIGH);
  barrierGate.write(GATE_CLOSED);
  break;

case STATE_PEDESTRIAN:
  digitalWrite(PIN_RED, HIGH);
  barrierGate.write(GATE_CLOSED);
  break;

case STATE_EMERGENCY:
  digitalWrite(PIN_RED, HIGH);
  barrierGate.write(GATE_CLOSED);
  break;

case STATE_FAULT:
  break;
}
}

void updateStreetlight() {
int ldrValue = analogRead(PIN_LDR);
if (ldrValue < LDR_THRESHOLD) {
digitalWrite(PIN_STREETLIGHT, HIGH);
} else {
digitalWrite(PIN_STREETLIGHT, LOW);
}
}

void loop() {
updateStreetlight();
unsigned long elapsed = millis() - stateStartTime;

if (digitalRead(PIN_BTN_EMERGENCY) == LOW) {
if (currentState != STATE_EMERGENCY) {
activateState(STATE_EMERGENCY);
}
return;
}

if (currentState == STATE_EMERGENCY) {
if ((millis() / 250) % 2 == 0) {
digitalWrite(PIN_RED, HIGH);
tone(PIN_BUZZER, 1000);
} else {
digitalWrite(PIN_RED, LOW);
noTone(PIN_BUZZER);
}
return;
}

if (digitalRead(PIN_PED) == LOW) {
delay(50);
if (digitalRead(PIN_PED) == LOW) {
pedestrianRequest = true;
}
}

if (digitalRead(PIN_RED) == HIGH && digitalRead(PIN_GREEN) == HIGH) {
activateState(STATE_FAULT);
}

switch (currentState) {
case STATE_RED:
if (pedestrianRequest) {
pedestrianRequest = false;
activateState(STATE_PEDESTRIAN);
} else if (elapsed >= DUR_RED) {
activateState(STATE_GREEN);
}
break;

case STATE_GREEN:
  if (!greenExtended && digitalRead(PIN_BTN_VEHICLE) == LOW) {
    delay(50);
    if (digitalRead(PIN_BTN_VEHICLE) == LOW) {
      greenExtended = true;
    }
  }

  if (elapsed >= DUR_GREEN + (greenExtended ? DUR_EXTENSION : 0)) {
    activateState(STATE_YELLOW);
  }
  break;

case STATE_YELLOW:
  if (elapsed >= DUR_YELLOW) {
    activateState(STATE_RED);
  }
  break;

case STATE_PEDESTRIAN:
  tone(PIN_BUZZER, 800);
  if (elapsed >= DUR_PEDESTRIAN) {
    noTone(PIN_BUZZER);
    activateState(STATE_GREEN);
  }
  break;

case STATE_FAULT:
  digitalWrite(PIN_YELLOW, (millis() / 100) % 2);
  tone(PIN_BUZZER, 2000);
  break;
}
}