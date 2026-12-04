# LiDAR-Based Smart Guidance Spectacles

> **Status:** Hardware Concept, Architecture Deck & Reference ESP32 Firmware (**Team SolveX**)  
> Wearable assistive spectacles using **LiDAR**, **ESP32**, and **silent haptic vibration feedback** to help visually impaired users detect head- and chest-level obstacles.

---

## Project Overview

Traditional white canes detect ground-level obstacles well but offer limited protection against upper-body, head-level, and overhanging hazards. Audio-only navigation aids can mask crucial environmental sounds such as traffic.

**LiDAR Smart Spectacles** explores a lightweight, hands-free wearable alternative that measures forward obstacle distance with LiDAR and communicates proximity through intuitive, graded haptic vibration pulses.

---

## System Architecture

```mermaid
flowchart LR
    BATT["Rechargeable Battery"] --> ESP["ESP32 Microcontroller"]
    LIDAR["LiDAR Sensor\nForward Distance (UART/I2C)"] --> ESP
    ESP -->|"PWM Signal"| DRV["Transistor + Flyback Diode\nHaptic Driver"]
    DRV --> VIB["Vibration Motor\nGraded Tactile Alerts"]
```

Detailed hardware breakdown, cost estimate, and alert zone logic are documented in [docs/hardware_architecture.md](./docs/hardware_architecture.md).

---

## Hardware Stack & Estimated Cost

Estimated prototype cost (from presentation deck): **`₹2,500 – ₹4,000`**

- **ESP32 Microcontroller** — Distance reading, noise filtering, and PWM haptic modulation
- **Compact LiDAR Module** — Real-time obstacle distance measurement
- **Driver Stage (Transistor + Flyback Diode)** — Safe current switching and inductive spike protection
- **Haptic Vibration Motor** — Silent, eyes-free tactile feedback
- **Rechargeable Battery** — Portable power supply

---

## Key Features

- Real-time head- and chest-level obstacle detection
- Silent, non-intrusive haptic vibration cues instead of blocking ambient audio
- Hands-free wearable form factor with low-cost off-the-shelf components
- Distance-proportional alert intensity (caution -> near -> hazard)

---

## Repository Structure

```text
LIDAR-Smart-Spectacles/
├── docs/
│   ├── LiDAR_Smart_Spectacles_Presentation.pdf  # Original Team SolveX concept presentation
│   └── hardware_architecture.md                 # Block diagram, BOM & distance-zone mapping
├── firmware/
│   └── lidar_haptic_spectacles/
│       └── lidar_haptic_spectacles.ino          # Reference ESP32 LiDAR-to-PWM haptic sketch
├── LICENSE
└── README.md
```

> **Note:** `firmware/lidar_haptic_spectacles/lidar_haptic_spectacles.ino` is a **reference/starter implementation** matching the hardware architecture described in the presentation deck. Verify your LiDAR sensor's UART/I2C pinout and voltage levels before flashing.

---

## Future Enhancements

- AI-assisted object and curb/stair recognition
- Dual-sensor / camera fusion for wider field of view
- Bluetooth companion mobile app & GPS turn-by-turn cues
- Fall detection and emergency alert trigger

---

## Author & License

**Aman Gupta** — B.E. Electronics and Computer Science (`TECHY-ENTHUSIAST` / Team SolveX)  
Licensed under the [MIT License](./LICENSE).
