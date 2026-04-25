/**
 * Face Tracking Robotic Head — Servo Controller
 * ================================================
 * Smoothed PWM servo control with angle clamping
 * and gradual return-to-center behavior.
 */

#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <ESP32Servo.h>

class ServoController {
public:
    /**
     * Initialize the servo on the specified GPIO pin.
     * @param pin       GPIO pin for servo signal
     * @param minAngle  Minimum safe angle (default 20)
     * @param maxAngle  Maximum safe angle (default 160)
     */
    void begin(int pin, int minAngle = 20, int maxAngle = 160);

    /**
     * Set the target angle. The servo will smoothly
     * interpolate toward this value.
     * @param angle  Raw angle from serial (-80 to +80).
     *               Internally mapped to servo range (center = 90).
     */
    void setTarget(int angle);

    /**
     * Call every loop iteration to advance the servo
     * toward its target with smoothing.
     */
    void update();

    /**
     * Get the current (smoothed) servo angle.
     */
    int getCurrentAngle() const;

    /**
     * Immediately move to center position (90°).
     */
    void center();

private:
    Servo _servo;
    int   _pin;
    int   _minAngle;
    int   _maxAngle;
    float _currentAngle;
    float _targetAngle;

    static constexpr float SMOOTH_FACTOR = 0.15f;
    static constexpr int   CENTER_ANGLE  = 90;
};

#endif // SERVO_CONTROLLER_H
