# Smart Classroom Projector Automation System

An embedded system project that automates classroom projector control using
ultrasonic distance sensing and IR signal transmission. When a hand or object
is detected within 10cm of the sensor, the system instantly transmits a
pre-captured IR hex code to turn ON the projector — no remote needed.

## Key Features
- Touchless projector control via hand gesture detection
- HC-SR04 ultrasonic sensor for accurate distance measurement
- IR LED transmitter replicates original projector remote signal (NEC protocol)
- IR receiver verifies that signal was actually transmitted
- LED indicator provides visual feedback at each step
- 2-second cooldown prevents accidental re-triggering
- Serial Monitor output for real-time debugging

## Hardware Connections
| Component | Arduino Pin | Notes |
|-----------|-------------|-------|
| Ultrasonic TRIG | A4 | Trigger pulse output |
| Ultrasonic ECHO | A5 | Echo pulse input |
| IR LED Transmitter | Pin 3 | 100Ω resistor to GND |
| IR Receiver (TSOP) | Pin 2 | Signal verification |
| Indicator LED | Pin 7 | 220Ω resistor to GND |

## Captured IR Hex Code
| Projector Command | Hex Code | Protocol | Bits |
|-------------------|----------|----------|------|
| Power ON | 0xF00FF483 | NEC | 32 |

## How It Works
1. HC-SR04 sensor continuously measures distance every 30ms
2. If object detected within 10cm → Indicator LED flashes (hand confirmed)
3. IR LED transmits 0xF00FF483 via NEC protocol (38kHz modulated signal)
4. Indicator LED flashes again (signal sent confirmation)
5. IR Receiver verifies the transmitted signal → LED flashes 3rd time
6. Serial Monitor prints distance and confirmed hex code
7. 2-second cooldown → system resets and waits for next trigger

## LED Behavior
| Flash | Meaning |
|-------|---------|
| 1st flash | Hand/object detected within 10cm |
| 2nd flash | IR signal being transmitted |
| 3rd flash | IR receiver confirmed signal received |

## Development Phases
| Phase | What We Did | Result |
|-------|-------------|--------|
| Phase 1 | IR Transmitter test only | Projector responded ✓ |
| Phase 2 | IR Receiver + LED test | LED flashed on signal ✓ |
| Phase 3 | Ultrasonic integration | Full system working ✓ |

## COAL Concepts Demonstrated
| Concept | Application |
|---------|-------------|
| Port I/O | Pins configured as input/output using pinMode() |
| Timing & Delays | delay() controls precise timing for sonar and IR |
| Conditional Branching | if statements check distance threshold |
| Binary/Hex Representation | 0xF00FF483 is 32-bit NEC protocol binary command |
| Registers & Variables | distance and IR code stored in MCU registers |

## Libraries Used
- **IRremote.h** — IR signal transmission and reception
- **NewPing.h** — Ultrasonic sensor distance measurement

## Team Members
- Zainab Zahid (2024-CS-124)
- Sana Zahra (2024-CS-135)
- Asra Shaheen (2024-CS-139)
- Aiza Nadeem (2024-CS-144)

**Supervisor:** Sir Ashir | **Department of CS, UET Lahore**
