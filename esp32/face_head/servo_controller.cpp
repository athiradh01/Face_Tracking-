/**
 * Face Tracking Robotic Head — Servo Controller Implementation
 * =============================================================
 */

#include "servo_controller.h"

void ServoController::begin(int pin, int minAngle, int maxAngle) {
    _pin = pin;
    _minAngle = minAngle;
    _maxAngle = maxAngle;
    _currentAngle = CENTER_ANGLE;
    _targetAngle = CENTER_ANGLE;

    _servo.attach(_pin, 500, 2400);  // Standard servo pulse range
    _servo.write(CENTER_ANGLE);
}

void ServoController::setTarget(int angle) {
    // Map from [-80, 80] to servo degrees (center = 90)
    int mapped = CENTER_ANGLE + angle;

    // Clamp to safe range
    if (mapped < _minAngle) mapped = _minAngle;
    if (mapped > _maxAngle) mapped = _maxAngle;

    _targetAngle = (float)mapped;
}

void ServoController::update() {
    // Exponential smoothing for fluid motion
    _currentAngle += (_targetAngle - _currentAngle) * SMOOTH_FACTOR;

    // Clamp again for safety
    if (_currentAngle < _minAngle) _currentAngle = _minAngle;
    if (_currentAngle > _maxAngle) _currentAngle = _maxAngle;

    _servo.write((int)_currentAngle);
}

int ServoController::getCurrentAngle() const {
    return (int)_currentAngle;
}

void ServoController::center() {
    _targetAngle = CENTER_ANGLE;
    _currentAngle = CENTER_ANGLE;
    _servo.write(CENTER_ANGLE);
}
