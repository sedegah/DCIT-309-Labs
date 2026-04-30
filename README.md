# Smart Traffic & Lighting System  
University of Ghana — DCIT 309: Embedded Systems & IoT

This project is a microcontroller-based prototype designed to improve urban traffic management and energy efficiency. It integrates an intelligent traffic signal system with automated street lighting using an Arduino Uno.

The system simulates a real-world municipal intersection, optimising traffic flow while reducing unnecessary electricity consumption.

---

## Features

### Adaptive Traffic Control
Implements a three-state traffic system (Red → Green → Yellow) using a non-blocking state machine.

### Vehicle Detection
Detects vehicles on minor roads and extends the green phase dynamically to reduce congestion.

### Automated Street Lighting
Uses a Light Dependent Resistor (LDR) to switch streetlights on or off based on ambient light levels.

### Emergency Override
Provides a high-priority manual trigger that:
- Forces all traffic lights to red
- Activates a buzzer
- Pauses normal system operation until cleared

### Safety Barrier (Servo Motor)
A servo-controlled barrier:
- Closed (0°) during red
- Open (90°) during green and yellow

---

## Hardware Requirements

### Microcontroller
- Arduino Uno (ATmega328P)

### Inputs
- 1 × LDR (Photoresistor)
- 3 × Push Buttons:
  - Emergency Override
  - Vehicle Detection
  - Pedestrian Request

### Outputs
- 3 × Traffic LEDs (Red, Yellow, Green)
- 1 × Streetlight LED
- 1 × Active Buzzer
- 1 × Servo Motor

---

## System Architecture

The system is built using a non-blocking loop with `millis()` timing instead of `delay()`. This ensures:
- Real-time responsiveness
- Immediate handling of emergency inputs
- Smooth state transitions

---

## Traffic Timing

| State   | Duration | Servo Position |
|---------|----------|----------------|
| RED     | 5 s      | 0° (Closed)    |
| GREEN   | 5 s*     | 90° (Open)     |
| YELLOW  | 2 s      | 90° (Clearing) |

*The green phase may extend (up to approximately 10 seconds) when a vehicle is detected.*

---

## System Logic Overview

1. Check Emergency Button  
   - If pressed, enter Emergency Mode  

2. Read LDR  
   - Dark → Streetlight ON  
   - Bright → Streetlight OFF  

3. Run Traffic State Machine  
   - GREEN → YELLOW → RED cycle  

4. Vehicle Detection (during GREEN)  
   - Extend green phase if triggered  

---

## Repository Structure

```

.
├── sketch.ino        # Main Arduino source code
├── diagram.json      # System diagram / flowchart definition
├── README.md         # Project documentation

```

---

## Getting Started

1. Clone the repository:
```

git clone [https://github.com/your-username/smart-traffic-system.git](https://github.com/your-username/smart-traffic-system.git)

```

2. Open `sketch.ino` in the Arduino IDE

3. Connect your Arduino Uno and upload the code

4. Assemble the circuit based on your design

---

## Diagram

The system flow and architecture are defined in:

```

diagram.json

```

This file can be imported into diagram tools or visualisation environments for rendering.

---

## Assumptions and Limitations

### Assumptions
- The LDR threshold is calibrated for the environment
- The vehicle button simulates a real sensor
- Pedestrian requests are handled at safe transition points

### Limitations
- Designed for a single intersection only
- No network synchronisation between intersections
- The servo barrier does not include obstacle detection

---

## Author

Kimathi Sedegah  
Computer Science Student, University of Ghana  
ID: 22237205
```
