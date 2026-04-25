"""
Face Tracking Robotic Head — Configuration Constants
=====================================================
All tunable parameters for the vision pipeline,
tracking algorithm, and serial communication.
"""

# ── Camera ────────────────────────────────────────────
CAMERA_INDEX = 0            # Default webcam device index
FRAME_WIDTH = 640           # Capture resolution width
FRAME_HEIGHT = 480          # Capture resolution height

# ── Face Detection ────────────────────────────────────
# Haar cascade ships with opencv-python, no extra download needed.
CASCADE_FILE = "haarcascade_frontalface_default.xml"
SCALE_FACTOR = 1.3          # detectMultiScale scale factor
MIN_NEIGHBORS = 5           # detectMultiScale min neighbors
MIN_FACE_SIZE = (60, 60)   # Minimum face bounding box (px)

# ── Tracking ──────────────────────────────────────────
BUFFER_SIZE = 5             # Moving average window (deque size)
SMOOTHING_FACTOR = 0.3      # Exponential smoothing alpha (0–1)
DEADZONE_PX = 80            # Pixel deadzone around frame center

# ── Angle Mapping ─────────────────────────────────────
ANGLE_MIN = -80             # Minimum output angle (degrees)
ANGLE_MAX = 80              # Maximum output angle (degrees)

# ── Timing ────────────────────────────────────────────
UPDATE_INTERVAL_MS = 60     # Minimum ms between serial sends
FACE_LOST_THRESHOLD = 15    # Frames without face → NO_FACE state
CENTER_RETURN_SPEED = 0.05  # Smoothing factor for return-to-center

# ── Serial ────────────────────────────────────────────
SERIAL_PORT = "/dev/ttyUSB0"    # Default serial port (override via CLI)
BAUD_RATE = 115200              # Serial baud rate
SERIAL_TIMEOUT = 1              # Read timeout (seconds)
RECONNECT_DELAY = 2             # Seconds between reconnection attempts

# ── Display ───────────────────────────────────────────
SHOW_PREVIEW = True         # Show OpenCV preview window
PREVIEW_WINDOW_NAME = "Face Tracker"
MINI_PREVIEW_SCALE = 0.25   # PIP raw feed size relative to main window (0–1)
