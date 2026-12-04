# LiDAR Smart Spectacles — Hardware Architecture & BOM

This document summarizes the hardware architecture, component selection, and cost estimate from **Team SolveX**'s presentation deck ([`LiDAR_Smart_Spectacles_Presentation.pdf`](./LiDAR_Smart_Spectacles_Presentation.pdf)).

## System Block Diagram

```mermaid
flowchart LR
    BATT["Rechargeable Li-ion Battery\n+ Charging / Regulator"] --> ESP["ESP32 Microcontroller\nDistance Filtering & Zone Logic"]
    LIDAR["Compact LiDAR Sensor\nHead / Chest Obstacle Range"] -->|"UART / I2C"| ESP
    ESP -->|"PWM Control Signal"| DRV["Driver Stage\nNPN Transistor / MOSFET\n+ Flyback Diode"]
    DRV --> VIB["Haptic Vibration Motor\nSilent Tactile Alert"]
```

## Hardware Components & Estimated Budget

Estimated prototype build cost from the project deck: **`₹2,500 – ₹4,000`**

| Component | Function | Notes |
| :--- | :--- | :--- |
| **ESP32 Microcontroller** | Reads LiDAR frames, filters spikes, drives PWM haptics | Low-power sleep/BLE ready for future mobile integration |
| **Compact LiDAR Module** | Forward head/chest-level distance sensing | Point-to-point ToF/LiDAR (e.g., TFmini-S UART or VL53L1X I2C class) |
| **Driver Stage (Transistor + Diode)** | Protects ESP32 GPIO from motor inductive kickback & current draw | Flyback diode across vibration motor terminals |
| **Vibration Motor** | Silent tactile feedback to the wearer | Coin / ERM haptic motor mounted cleanly on temple arm |
| **Rechargeable Battery** | Portable wearable power source | Li-ion / LiPo cell with TP4056 charger + 3.3V/5V regulation |

## Haptic Alert Zones (Reference Firmware)

| Measured Distance | Zone | Haptic Pattern |
| :--- | :--- | :--- |
| `> 180 cm` | Clear | Motor off |
| `100 – 180 cm` | Caution | Gentle periodic pulse |
| `50 – 100 cm` | Near Obstacle | Medium pulse rate & duty cycle |
| `< 50 cm` | Immediate Hazard | Strong rapid/continuous haptic warning |
