# Hardware Wiring Guide — Face Tracking Robotic Head

## Components Required

| # | Component | Specification |
|---|-----------|--------------|
| 1 | ESP32 Dev Board | ESP32-WROOM-32 or similar |
| 2 | SG90 / MG996R Servo | 5V, standard hobby servo |
| 3 | SH1106 OLED Display | 128×64, I2C interface |
| 4 | USB Camera | Any UVC-compatible webcam |
| 5 | External 5V Power | For servo (≥1A recommended) |
| 6 | USB Cable | ESP32 ↔ PC (data + power) |
| 7 | Jumper Wires | Male-to-male / male-to-female |
| 8 | Breadboard | Optional, for prototyping |

## Wiring Diagram

```
                    ┌──────────────┐
                    │   ESP32      │
                    │              │
    Servo Signal ←──┤ GPIO 13      │
                    │              │
     OLED SDA  ←────┤ GPIO 21      │
     OLED SCL  ←────┤ GPIO 22      │
                    │              │
     OLED VCC  ←────┤ 3.3V         │
     OLED GND  ←────┤ GND ─────────┼──── Common GND
                    │              │         │
                    └──────┬───────┘         │
                           │ USB              │
                           │ to PC            │
                           │                  │
                    ┌──────┴───────┐         │
                    │   5V PSU     │         │
                    │   (External) ├─────────┘
                    │   VCC → Servo VCC
                    │   GND → Servo GND (& ESP32 GND)
                    └──────────────┘
```

## Connection Table

| Wire | From | To | Notes |
|------|------|----|-------|
| 1 | ESP32 GPIO 13 | Servo Signal (Orange/Yellow) | PWM control |
| 2 | External 5V VCC | Servo VCC (Red) | **Do NOT power from ESP32** |
| 3 | External 5V GND | Servo GND (Brown/Black) | Common ground |
| 4 | ESP32 GND | External 5V GND | **Must share ground** |
| 5 | ESP32 GPIO 21 | OLED SDA | I2C data |
| 6 | ESP32 GPIO 22 | OLED SCL | I2C clock |
| 7 | ESP32 3.3V | OLED VCC | Display power |
| 8 | ESP32 GND | OLED GND | Display ground |

## ⚠️ Important Notes

1. **Servo Power**: Always use an external 5V supply for the servo. Drawing from ESP32's 3.3V/5V pin will cause brownouts and resets.
2. **Common Ground**: The ESP32 GND and external power supply GND **must** be connected together.
3. **I2C Pull-ups**: Most SH1106 modules have built-in pull-up resistors. If not, add 4.7kΩ pull-ups on SDA and SCL to 3.3V.
4. **USB Connection**: The ESP32 connects to the PC via USB for both serial communication and ESP32 power.
