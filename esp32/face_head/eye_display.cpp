/**
 * Face Tracking Robotic Head — OLED Eye Display Implementation
 */

#include "eye_display.h"

void EyeDisplay::begin() {
    _display = new U8G2_SH1106_128X64_NONAME_F_HW_I2C(U8G2_R0, U8X8_PIN_NONE);
    _display->begin();
    _display->setFont(u8g2_font_6x10_tf);
    _nextBlinkTime = millis() + random(BLINK_MIN_INTERVAL, BLINK_MAX_INTERVAL);
    _state = EyeState::CLOSED;
    render();
}

void EyeDisplay::setState(EyeState state) { _state = state; }
void EyeDisplay::setAngle(int angle) { _angle = constrain(angle, -80, 80); }

void EyeDisplay::render() {
    _display->clearBuffer();
    int pupilOffset = (_state == EyeState::TRACKING) ? mapAngleToPupilOffset(_angle) : 0;
    bool showClosed = (_state == EyeState::CLOSED) || _blinking;

    if (showClosed) {
        drawClosedEye(LEFT_EYE_X, LEFT_EYE_Y);
        drawClosedEye(RIGHT_EYE_X, RIGHT_EYE_Y);
    } else {
        drawOpenEye(LEFT_EYE_X, LEFT_EYE_Y, pupilOffset);
        drawOpenEye(RIGHT_EYE_X, RIGHT_EYE_Y, pupilOffset);
    }
    _display->sendBuffer();
}

void EyeDisplay::updateBlink() {
    unsigned long now = millis();
    if (_blinking) {
        if (now - _blinkStartTime >= BLINK_DURATION_MS) {
            _blinking = false;
            _nextBlinkTime = now + random(BLINK_MIN_INTERVAL, BLINK_MAX_INTERVAL);
        }
    } else {
        if (_state != EyeState::CLOSED && now >= _nextBlinkTime) {
            _blinking = true;
            _blinkStartTime = now;
        }
    }
}

bool EyeDisplay::isBlinking() const { return _blinking; }

void EyeDisplay::drawOpenEye(int eyeX, int eyeY, int pupilOffset) {
    _display->setDrawColor(1);
    _display->drawRBox(eyeX, eyeY, EYE_WIDTH, EYE_HEIGHT, EYE_RADIUS);
    int pupilCX = eyeX + EYE_WIDTH / 2 + pupilOffset;
    int pupilCY = eyeY + EYE_HEIGHT / 2;
    _display->setDrawColor(0);
    _display->drawDisc(pupilCX, pupilCY, PUPIL_RADIUS);
    _display->setDrawColor(1);
    _display->drawDisc(pupilCX + HIGHLIGHT_OFFSET_X, pupilCY + HIGHLIGHT_OFFSET_Y, HIGHLIGHT_RADIUS);
    _display->setDrawColor(1);
}

void EyeDisplay::drawClosedEye(int eyeX, int eyeY) {
    int lineY = eyeY + EYE_HEIGHT / 2;
    _display->setDrawColor(1);
    _display->drawRBox(eyeX, lineY - 2, EYE_WIDTH, 4, 2);
}

int EyeDisplay::mapAngleToPupilOffset(int angle) {
    return (int)((float)angle / 80.0f * PUPIL_MAX_OFFSET);
}
