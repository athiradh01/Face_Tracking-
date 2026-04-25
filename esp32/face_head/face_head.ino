/**
 * Face Tracking Robotic Head — Main Sketch
 * ==========================================
 * ESP32 firmware that receives face tracking data over serial,
 * drives a servo for head pan, and renders expressive eye
 * animations on an SH1106 OLED display.
 *
 * Serial Protocol:  "angle,state\n"
 *   angle: -80 to +80 (integer)
 *   state: 1 = face detected, 0 = no face
 *
 * Hardware:
 *   Servo signal  → GPIO 13
 *   OLED SDA      → GPIO 21
 *   OLED SCL      → GPIO 22
 */

#include "servo_controller.h"
#include "eye_display.h"
#include "behavior.h"

// ── Pin Definitions ──────────────────────────────────
#define SERVO_PIN 13

// ── Timing ───────────────────────────────────────────
#define SERIAL_BAUD 115200
#define SERVO_UPDATE_MS 20       // 50 Hz servo update
#define EYE_UPDATE_MS 30         // ~33 Hz eye refresh
#define WATCHDOG_TIMEOUT_MS 5000 // Return to center if no data

// ── Global Objects ───────────────────────────────────
ServoController servoCtrl;
EyeDisplay      eyes;
Behavior        behavior;

// ── Timing Variables ─────────────────────────────────
unsigned long lastServoUpdate = 0;
unsigned long lastEyeUpdate = 0;

// ── Serial Parsing ───────────────────────────────────
String serialBuffer = "";

void setup() {
    Serial.begin(SERIAL_BAUD);
    Serial.println("[FaceHead] Booting...");

    // Initialize servo
    servoCtrl.begin(SERVO_PIN);
    Serial.println("[FaceHead] Servo initialized on GPIO 13");

    // Initialize OLED eyes
    eyes.begin();
    Serial.println("[FaceHead] OLED eyes initialized");

    // Initialize behavior
    behavior.begin();
    Serial.println("[FaceHead] System ready. Waiting for data...");
}

void loop() {
    unsigned long now = millis();

    // ── Read Serial ──────────────────────────────
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n') {
            parseCommand(serialBuffer);
            serialBuffer = "";
        } else if (c != '\r') {
            serialBuffer += c;
        }
    }

    // ── Watchdog: no data for too long ───────────
    if (behavior.isWatchdogTriggered(WATCHDOG_TIMEOUT_MS)) {
        behavior.processCommand(0, 0);  // Force NO_FACE + center
    }

    // ── Update Servo ─────────────────────────────
    if (now - lastServoUpdate >= SERVO_UPDATE_MS) {
        lastServoUpdate = now;

        if (behavior.getState() == BehaviorState::FACE) {
            servoCtrl.setTarget(behavior.getAngle());
        } else {
            servoCtrl.setTarget(0);  // Return to center
        }
        servoCtrl.update();
    }

    // ── Update Eyes ──────────────────────────────
    if (now - lastEyeUpdate >= EYE_UPDATE_MS) {
        lastEyeUpdate = now;

        eyes.updateBlink();

        if (behavior.getState() == BehaviorState::FACE) {
            eyes.setState(EyeState::TRACKING);
            eyes.setAngle(behavior.getAngle());
        } else {
            eyes.setState(EyeState::CLOSED);
        }

        eyes.render();
    }
}

/**
 * Parse a serial command in format "angle,state"
 */
void parseCommand(const String& cmd) {
    int commaIndex = cmd.indexOf(',');
    if (commaIndex < 0) return;  // Invalid format

    String angleStr = cmd.substring(0, commaIndex);
    String stateStr = cmd.substring(commaIndex + 1);

    int angle = angleStr.toInt();
    int state = stateStr.toInt();

    // Validate ranges
    angle = constrain(angle, -80, 80);
    state = (state == 1) ? 1 : 0;

    behavior.processCommand(angle, state);
}
