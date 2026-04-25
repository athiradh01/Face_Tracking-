/**
 * Face Tracking Robotic Head — Behavior Implementation
 */

#include "behavior.h"
#include <Arduino.h>

void Behavior::begin() {
    _state = BehaviorState::NO_FACE;
    _angle = 0;
    _newData = false;
    _lastDataTime = millis();
}

void Behavior::processCommand(int angle, int state) {
    _angle = angle;
    _state = (state == 1) ? BehaviorState::FACE : BehaviorState::NO_FACE;
    _newData = true;
    _lastDataTime = millis();
}

BehaviorState Behavior::getState() const { return _state; }
int Behavior::getAngle() const { return _angle; }
bool Behavior::hasNewData() const { return _newData; }
void Behavior::clearNewData() { _newData = false; }
unsigned long Behavior::getLastDataTime() const { return _lastDataTime; }

bool Behavior::isWatchdogTriggered(unsigned long timeoutMs) const {
    return (millis() - _lastDataTime) > timeoutMs;
}
