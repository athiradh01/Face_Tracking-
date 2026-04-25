/**
 * Face Tracking Robotic Head — OLED Eye Display
 * ===============================================
 * Renders expressive eye animations on an SH1106
 * 128x64 OLED display via I2C.
 *
 * Features:
 *   - Open / Closed / Tracking eye states
 *   - Pupil follows face tracking angle
 *   - Random blinking for lifelike behavior
 *   - Highlight dot for realism
 */

#ifndef EYE_DISPLAY_H
#define EYE_DISPLAY_H

#include <U8g2lib.h>

enum class EyeState {
    CLOSED,     // Thin line (no face / blinking)
    OPEN,       // Default open, pupils centered
    TRACKING    // Open with pupil offset following angle
};

class EyeDisplay {
public:
    /**
     * Initialize the OLED display.
     * Uses hardware I2C (SDA=21, SCL=22 on ESP32).
     */
    void begin();

    /**
     * Render the eyes based on current state and angle.
     * Call this every loop iteration.
     */
    void render();

    /**
     * Set the eye state.
     */
    void setState(EyeState state);

    /**
     * Set the tracking angle for pupil offset.
     * @param angle  Range [-80, 80] from serial data.
     */
    void setAngle(int angle);

    /**
     * Process blinking logic. Call every loop iteration.
     * Handles random blink intervals automatically.
     */
    void updateBlink();

    /**
     * Check if the eyes are currently in a blink.
     */
    bool isBlinking() const;

private:
    U8G2_SH1106_128X64_NONAME_F_HW_I2C* _display = nullptr;

    EyeState _state = EyeState::CLOSED;
    int      _angle = 0;

    // Blinking
    bool          _blinking = false;
    unsigned long _blinkStartTime = 0;
    unsigned long _nextBlinkTime = 0;

    static constexpr unsigned long BLINK_DURATION_MS = 120;
    static constexpr unsigned long BLINK_MIN_INTERVAL = 2500;
    static constexpr unsigned long BLINK_MAX_INTERVAL = 5000;

    // Eye geometry constants
    static constexpr int SCREEN_WIDTH  = 128;
    static constexpr int SCREEN_HEIGHT = 64;

    // Left eye
    static constexpr int LEFT_EYE_X = 16;
    static constexpr int LEFT_EYE_Y = 12;
    static constexpr int EYE_WIDTH  = 40;
    static constexpr int EYE_HEIGHT = 40;
    static constexpr int EYE_RADIUS = 8;

    // Right eye
    static constexpr int RIGHT_EYE_X = 72;
    static constexpr int RIGHT_EYE_Y = 12;

    // Pupil
    static constexpr int PUPIL_RADIUS = 8;
    static constexpr int PUPIL_MAX_OFFSET = 18;  // Max pixel offset from center

    // Highlight
    static constexpr int HIGHLIGHT_RADIUS = 3;
    static constexpr int HIGHLIGHT_OFFSET_X = -4;
    static constexpr int HIGHLIGHT_OFFSET_Y = -4;

    // Drawing helpers
    void drawOpenEye(int eyeX, int eyeY, int pupilOffset);
    void drawClosedEye(int eyeX, int eyeY);
    int  mapAngleToPupilOffset(int angle);
};

#endif // EYE_DISPLAY_H
