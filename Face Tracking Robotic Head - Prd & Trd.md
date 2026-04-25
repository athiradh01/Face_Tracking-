

Product Requirements Document (PRD)
## 1. Overview
The Face Tracking Robotic Head is an interactive robotic system that detects a human face using computer
vision and physically tracks it using a servo-driven head. The system also displays expressive eye animations
to simulate lifelike behavior.
## 2. Objectives
Real-time face detection and tracking
Smooth and stable servo movement
Expressive feedback using OLED display (eyes)
Low latency interaction (<200ms)
## 3. Key Features
## Core Features
Face detection using OpenCV Haar Cascade
Smoothed face tracking using moving average
Deadzone-based jitter reduction
Servo-based pan motion
Serial communication between PC and ESP32
## Interaction Features
Eye animation (open, closed, tracking)
Random blinking behavior
Eye direction follows face position
Eyes close when no face detected
## Behavioral Features
Smooth return-to-center when no face
Stable tracking with minimal jitter
State-based behavior (FACE / NO FACE)
## 4. Functional Requirements
Detect face within ~1 second
Maintain stable tracking at ~15–30 FPS
Servo updates every ~60ms
Angle range: -80° to +80°
System should handle moderate lighting variation
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## 1

- Non-Functional Requirements
## Latency < 200ms
Continuous operation for 2+ hours
Smooth, human-like motion
Modular and extensible codebase
## 6. Success Metrics
Tracking stability (minimal jitter)
Accurate face following (>90%)
Natural-looking motion
Responsive eye interaction
Technical Requirements Document (TRD)
## 1. System Architecture
The system is divided into two main components:
- Vision & Control (PC - Python)
Captures video input
Detects faces
Computes tracking angle
Sends commands via serial
- Actuation & Expression (ESP32)
Controls servo motor
Drives OLED display
Handles animation and behavior logic
## 2. Data Flow
Camera → Frame Capture → Face Detection → Position Averaging → Offset Calculation → Angle Mapping
## → Serial Transmission → Servo Movement + Eye Animation
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## 2

- Vision System (Python + OpenCV)
## Face Detection
## Haar Cascade Classifier
Grayscale conversion for performance
## Tracking Logic
Use first detected face
Compute face center (cx)
Maintain buffer using deque (size = 5)
Apply moving average for smoothing
## Offset Calculation
Offset = face_center_x - frame_center_x
## Angle Mapping
Normalize offset to range [-80, 80]
Apply smoothing: angle += (target_angle - angle) * SMOOTH
## Stability Techniques
Deadzone filtering (±80 px)
Moving average smoothing
Update throttling (60ms)
Change-based transmission
## Face Loss Handling
Track missing frames
After threshold → mark NO FACE
Gradual return to center
## 4. Communication Protocol
## Serial Format
## "angle,state\n"
angle: integer (-80 to 80)
state: 1 (face detected), 0 (no face)
## Example: "25,1\n"
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## 3

## Transmission Rules
Send only when change >1° or state changes
Maintain update delay (~60ms)
- ESP32 Control System
## Servo Control
PWM via ESP32Servo library
Angle mapped: 90 + received value
Constraints: 20° to 160°
## Motion Smoothing
current += (target - current) * 0.15
Prevents jitter
Ensures fluid motion
- OLED Display System (SH1106)
## Eye States
Closed (no face)
Open (face detected)
Tracking (pupil follows angle)
## Eye Rendering
White rounded rectangle = eyeball
Black circle = pupil
Highlight dot for realism
## Pupil Movement
Map angle (-80 to 80) → pixel offset (-18 to 18)
## 7. Behavior System
## Face Detected
Eyes open
Pupil tracks face
## •
## •
## •
## •
## •
## •
## •
## 1.
## 2.
## 3.
## •
## •
## •
## •
## •
## •
## 4

Random blinking
## No Face
Eyes closed
Servo slowly centers
## Blinking System
Random interval (2.5s – 5s)
Blink duration ~120ms
## 8. Performance Considerations
Reduce frame resolution if lag occurs
Use grayscale processing
Limit serial communication frequency
## 9. Safety Constraints
Servo angle limits enforced
Smooth transitions prevent mechanical stress
Serial reconnection handling required
## 10. Future Enhancements
Multi-face tracking (largest face selection)
DNN-based detection (better accuracy)
PID control instead of smoothing
Kalman filter prediction
Search/scanning behavior when idle
Voice interaction integration
## 11. Notes
This TRD reflects the current implemented system and should evolve as features are added.
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## •
## 5