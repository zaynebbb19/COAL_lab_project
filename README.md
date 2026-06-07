# Smart Classroom Projector Automation System

An assembly-level embedded system project that automates classroom projectors using distance sensing and IR control. When a teacher stands within 50cm of the podium for 30 seconds, the system sends an IR signal to turn ON the projector. After 2 minutes of absence, it automatically turns OFF.

## Key Features
- Automatic projector control based on teacher presence
- HC-SR04 ultrasonic sensor for touchless distance measurement
- IR LED to emulate projector remote signals
- 30-second delay prevents false triggers
- LED indicators for distance zones (Red: 0-50cm, Green: 51-100cm, Yellow: 101-150cm)
- COAL concepts: timers, port I/O, conditional branching

## Hardware Connections
| Component | Pin |
|-----------|-----|
| Ultrasonic TRIG | D12 |
| Ultrasonic ECHO | D13 |
| Red LED | D8 |
| Green LED | D9 |
| Yellow LED | D10 |
| IR LED (100Ω resistor) | D3 |

## How It Works
1. Ultrasonic sensor measures distance to teacher
2. System requires 30 continuous seconds within 50cm
3. IR LED sends ON signal to projector
4. After 2 minutes of absence, sends OFF signal

## Team Members
- Zainab Zahid (2024-CS-124)
- Sana Zahra (2024-CS-135)
- Asra Shaheen (2024-CS-139)
- Aiza Nadeem (2024-CS-144)

**Supervisor:** Sir Ashir | **Department of CS, UET Lahore**
