# 🤖 Face Tracking Robotic Head

An interactive robotic head that detects human faces using computer vision and physically tracks them with a servo-driven pan mechanism, while displaying expressive eye animations on an OLED display.

## ✨ Features

- **Real-time face detection** using OpenCV Haar Cascade
- **Smooth servo tracking** with exponential smoothing & deadzone filtering
- **Expressive OLED eyes** — pupils follow the face, random blinking, close when no face
- **Low latency** — < 200ms end-to-end response
- **Watchdog safety** — auto-centers if communication is lost

## 🏗️ Architecture

```
USB Camera → [Python PC App] → Serial → [ESP32] → Servo + OLED Eyes
```

| Component | Platform | Role |
|-----------|----------|------|
| Vision & Control | PC (Python) | Face detection, tracking, serial TX |
| Actuation & Expression | ESP32 (C++) | Servo PWM, OLED eyes, behavior FSM |

## 📁 Project Structure

```
├── python/
│   ├── config.py              # Tunable constants
│   ├── face_tracker.py        # Vision pipeline + serial communication
│   └── requirements.txt       # Python dependencies
├── esp32/face_head/
│   ├── face_head.ino          # Main Arduino sketch
│   ├── servo_controller.h/cpp # Smoothed servo control
│   ├── eye_display.h/cpp      # OLED eye rendering
│   └── behavior.h/cpp         # FACE/NO_FACE state machine
└── docs/
    └── wiring_guide.md        # Hardware connections
```

## 🔧 Hardware Required

| Component | Specification |
|-----------|--------------|
| ESP32 Dev Board | ESP32-WROOM-32 |
| Servo Motor | SG90 or MG996R |
| OLED Display | SH1106 128×64 I2C |
| USB Camera | Any UVC webcam |
| 5V Power Supply | ≥1A for servo |

> See [`docs/wiring_guide.md`](docs/wiring_guide.md) for full wiring instructions.

## 🚀 Quick Start

### Python (PC)
```bash
cd python/
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
python face_tracker.py --port /dev/ttyUSB0
```

### ESP32 (Arduino IDE)
1. Install libraries: **ESP32Servo**, **U8g2**
2. Open `esp32/face_head/face_head.ino`
3. Select board → ESP32 Dev Module
4. Upload at 115200 baud

### Test Mode (no hardware)
```bash
python face_tracker.py --no-serial
```

## 📡 Serial Protocol

```
Format: "angle,state\n"
  angle: -80 to +80 (integer)
  state: 1 (face) / 0 (no face)

Example: "25,1\n"
```

## 📄 License

MIT
