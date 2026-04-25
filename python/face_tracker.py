#!/usr/bin/env python3
"""
Face Tracking Robotic Head — Vision & Control Pipeline
=======================================================
Captures webcam frames, detects faces with Haar cascades,
computes a smoothed tracking angle, and transmits it over
serial to an ESP32 for servo + OLED eye control.

Usage:
    python face_tracker.py                       # defaults
    python face_tracker.py --port /dev/ttyUSB0   # explicit port
    python face_tracker.py --no-serial            # test without hardware
"""

import argparse
import sys
import time
from collections import deque

import cv2
import numpy as np

try:
    import serial
    SERIAL_AVAILABLE = True
except ImportError:
    SERIAL_AVAILABLE = False

import config as cfg


# ═══════════════════════════════════════════════════════
#  Serial Manager
# ═══════════════════════════════════════════════════════

class SerialManager:
    """Handles serial connection with auto-reconnect."""

    def __init__(self, port: str, baud: int, timeout: float):
        self.port = port
        self.baud = baud
        self.timeout = timeout
        self.connection = None

    def connect(self) -> bool:
        """Attempt to open the serial port."""
        try:
            self.connection = serial.Serial(
                port=self.port,
                baudrate=self.baud,
                timeout=self.timeout,
            )
            print(f"[Serial] Connected to {self.port} @ {self.baud} baud")
            time.sleep(2)  # ESP32 boot delay
            return True
        except serial.SerialException as e:
            print(f"[Serial] Connection failed: {e}")
            self.connection = None
            return False

    def send(self, angle: int, state: int) -> bool:
        """Send 'angle,state\\n' over serial. Returns False on failure."""
        if self.connection is None:
            return False
        message = f"{angle},{state}\n"
        try:
            self.connection.write(message.encode("utf-8"))
            self.connection.flush()
            return True
        except serial.SerialException as e:
            print(f"[Serial] Write error: {e}")
            self.connection = None
            return False

    def close(self):
        """Close the serial port."""
        if self.connection and self.connection.is_open:
            self.connection.close()
            print("[Serial] Connection closed")


# ═══════════════════════════════════════════════════════
#  Face Detector
# ═══════════════════════════════════════════════════════

class FaceDetector:
    """Wraps OpenCV Haar cascade face detection."""

    def __init__(self):
        cascade_path = cv2.data.haarcascades + cfg.CASCADE_FILE
        self.cascade = cv2.CascadeClassifier(cascade_path)
        if self.cascade.empty():
            raise RuntimeError(f"Failed to load cascade: {cascade_path}")
        print(f"[Detector] Loaded {cfg.CASCADE_FILE}")

    def detect(self, frame: np.ndarray):
        """
        Detect faces in a BGR frame.
        Returns list of (x, y, w, h) bounding boxes.
        """
        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        faces = self.cascade.detectMultiScale(
            gray,
            scaleFactor=cfg.SCALE_FACTOR,
            minNeighbors=cfg.MIN_NEIGHBORS,
            minSize=cfg.MIN_FACE_SIZE,
        )
        return faces


# ═══════════════════════════════════════════════════════
#  Tracking Engine
# ═══════════════════════════════════════════════════════

class TrackingEngine:
    """
    Converts raw face detections into a smoothed angle
    suitable for servo control.
    """

    def __init__(self, frame_width: int):
        self.frame_center = frame_width // 2
        self.buffer = deque(maxlen=cfg.BUFFER_SIZE)
        self.current_angle = 0.0
        self.last_sent_angle = 0
        self.last_state = 0
        self.frames_without_face = 0

    def update(self, faces) -> tuple[int, int]:
        """
        Process face detections and return (angle, state).

        angle: int in [ANGLE_MIN, ANGLE_MAX]
        state: 1 = face detected, 0 = no face
        """
        if len(faces) > 0:
            # ── Face detected ─────────────────────────
            self.frames_without_face = 0
            x, y, w, h = faces[0]  # Use first face
            face_cx = x + w // 2

            # Push to moving average buffer
            self.buffer.append(face_cx)
            avg_cx = int(np.mean(self.buffer))

            # Compute pixel offset from center
            offset = avg_cx - self.frame_center

            # Deadzone check
            if abs(offset) < cfg.DEADZONE_PX:
                target_angle = self.current_angle  # Hold current
            else:
                # Normalize offset to angle range
                max_offset = self.frame_center  # Maximum possible offset
                target_angle = np.clip(
                    (offset / max_offset) * cfg.ANGLE_MAX,
                    cfg.ANGLE_MIN,
                    cfg.ANGLE_MAX,
                )

            # Exponential smoothing
            self.current_angle += (target_angle - self.current_angle) * cfg.SMOOTHING_FACTOR
            state = 1
        else:
            # ── No face ───────────────────────────────
            self.frames_without_face += 1

            if self.frames_without_face >= cfg.FACE_LOST_THRESHOLD:
                # Gradually return to center
                self.current_angle += (0 - self.current_angle) * cfg.CENTER_RETURN_SPEED
                state = 0
                self.buffer.clear()
            else:
                # Brief loss — hold position
                state = 1

        angle_int = int(round(self.current_angle))
        angle_int = max(cfg.ANGLE_MIN, min(cfg.ANGLE_MAX, angle_int))
        return angle_int, state

    def should_send(self, angle: int, state: int) -> bool:
        """Check if we need to transmit (change > 1° or state flip)."""
        angle_changed = abs(angle - self.last_sent_angle) > 1
        state_changed = state != self.last_state
        return angle_changed or state_changed

    def mark_sent(self, angle: int, state: int):
        """Record the last sent values."""
        self.last_sent_angle = angle
        self.last_state = state


# ═══════════════════════════════════════════════════════
#  Preview Renderer
# ═══════════════════════════════════════════════════════

def draw_preview(frame: np.ndarray, faces, angle: int, state: int):
    """Draw detection boxes and HUD on the preview frame."""
    h, w = frame.shape[:2]

    # Draw face boxes
    for (x, y, fw, fh) in faces:
        cv2.rectangle(frame, (x, y), (x + fw, y + fh), (0, 255, 0), 2)
        cx, cy = x + fw // 2, y + fh // 2
        cv2.circle(frame, (cx, cy), 4, (0, 0, 255), -1)

    # Center line
    cv2.line(frame, (w // 2, 0), (w // 2, h), (100, 100, 100), 1)

    # HUD
    state_text = "FACE" if state == 1 else "NO FACE"
    color = (0, 255, 0) if state == 1 else (0, 0, 255)
    cv2.putText(frame, f"Angle: {angle}", (10, 30),
                cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 255, 255), 2)
    cv2.putText(frame, f"State: {state_text}", (10, 60),
                cv2.FONT_HERSHEY_SIMPLEX, 0.7, color, 2)

    return frame


def draw_pip(display: np.ndarray, raw: np.ndarray, scale: float = 0.25):
    """Overlay a small raw camera feed in the bottom-right corner."""
    h, w = display.shape[:2]
    pip_w = int(w * scale)
    pip_h = int(h * scale)
    pip = cv2.resize(raw, (pip_w, pip_h))

    pad = 10
    y1, y2 = h - pip_h - pad, h - pad
    x1, x2 = w - pip_w - pad, w - pad

    cv2.rectangle(display, (x1 - 2, y1 - 18), (x2 + 2, y2 + 2), (255, 255, 255), 2)
    display[y1:y2, x1:x2] = pip
    cv2.putText(display, "LIVE", (x1 + 4, y1 - 4),
                cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 255, 255), 1)
    return display


# ═══════════════════════════════════════════════════════
#  Main Loop
# ═══════════════════════════════════════════════════════

def main():
    parser = argparse.ArgumentParser(description="Face Tracking Robotic Head — PC Controller")
    parser.add_argument("--port", default=cfg.SERIAL_PORT, help="Serial port for ESP32")
    parser.add_argument("--baud", type=int, default=cfg.BAUD_RATE, help="Serial baud rate")
    parser.add_argument("--camera", type=int, default=cfg.CAMERA_INDEX, help="Camera device index")
    parser.add_argument("--no-serial", action="store_true", help="Run without serial (testing mode)")
    parser.add_argument("--no-preview", action="store_true", help="Disable preview window")
    args = parser.parse_args()

    # ── Initialize camera ──────────────────────────
    print(f"[Camera] Opening device {args.camera}...")
    cap = cv2.VideoCapture(args.camera)
    if not cap.isOpened():
        print("[Camera] ERROR: Could not open camera")
        sys.exit(1)

    cap.set(cv2.CAP_PROP_FRAME_WIDTH, cfg.FRAME_WIDTH)
    cap.set(cv2.CAP_PROP_FRAME_HEIGHT, cfg.FRAME_HEIGHT)
    actual_w = int(cap.get(cv2.CAP_PROP_FRAME_WIDTH))
    actual_h = int(cap.get(cv2.CAP_PROP_FRAME_HEIGHT))
    print(f"[Camera] Resolution: {actual_w}×{actual_h}")

    # ── Initialize components ──────────────────────
    detector = FaceDetector()
    tracker = TrackingEngine(actual_w)
    ser = None

    if not args.no_serial:
        if not SERIAL_AVAILABLE:
            print("[Serial] pyserial not installed. Running in no-serial mode.")
        else:
            ser = SerialManager(args.port, args.baud, cfg.SERIAL_TIMEOUT)
            if not ser.connect():
                print("[Serial] WARNING: Could not connect. Continuing without serial.")
                ser = None

    show_preview = cfg.SHOW_PREVIEW and not args.no_preview
    last_send_time = 0
    fps_counter = 0
    fps_timer = time.time()
    fps_display = 0

    print("\n[System] Face Tracking Robotic Head — RUNNING")
    print("[System] Press 'q' to quit\n")

    try:
        while True:
            ret, frame = cap.read()
            if not ret:
                print("[Camera] Frame capture failed")
                break

            # ── Detect ─────────────────────────────
            faces = detector.detect(frame)

            # ── Track ──────────────────────────────
            angle, state = tracker.update(faces)

            # ── Transmit ───────────────────────────
            now_ms = time.time() * 1000
            if now_ms - last_send_time >= cfg.UPDATE_INTERVAL_MS:
                if tracker.should_send(angle, state):
                    if ser:
                        success = ser.send(angle, state)
                        if not success:
                            # Try reconnect
                            print("[Serial] Attempting reconnect...")
                            time.sleep(cfg.RECONNECT_DELAY)
                            ser.connect()
                    tracker.mark_sent(angle, state)
                    last_send_time = now_ms

            # ── Preview ────────────────────────────
            if show_preview:
                raw_frame = frame.copy()
                display = draw_preview(frame.copy(), faces, angle, state)
                draw_pip(display, raw_frame, cfg.MINI_PREVIEW_SCALE)

                # FPS counter
                fps_counter += 1
                if time.time() - fps_timer >= 1.0:
                    fps_display = fps_counter
                    fps_counter = 0
                    fps_timer = time.time()
                cv2.putText(display, f"FPS: {fps_display}", (10, 90),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 255, 0), 2)

                cv2.imshow(cfg.PREVIEW_WINDOW_NAME, display)

                key = cv2.waitKey(1) & 0xFF
                if key == ord("q"):
                    break
            else:
                # Small delay to prevent CPU spin
                time.sleep(0.001)

    except KeyboardInterrupt:
        print("\n[System] Interrupted by user")

    finally:
        # ── Cleanup ────────────────────────────────
        print("[System] Shutting down...")
        if ser:
            ser.send(0, 0)  # Center and close eyes
            ser.close()
        cap.release()
        cv2.destroyAllWindows()
        print("[System] Done.")


if __name__ == "__main__":
    main()
