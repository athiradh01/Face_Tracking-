/**
 * Face Tracking Robotic Head — Behavior State Machine
 * ====================================================
 * Manages FACE / NO_FACE states and coordinates
 * servo + eye behavior accordingly.
 */

#ifndef BEHAVIOR_H
#define BEHAVIOR_H

enum class BehaviorState {
    NO_FACE,
    FACE
};

class Behavior {
public:
    void begin();
    void processCommand(int angle, int state);
    BehaviorState getState() const;
    int getAngle() const;
    bool hasNewData() const;
    void clearNewData();
    unsigned long getLastDataTime() const;
    bool isWatchdogTriggered(unsigned long timeoutMs = 5000) const;

private:
    BehaviorState _state = BehaviorState::NO_FACE;
    int _angle = 0;
    bool _newData = false;
    unsigned long _lastDataTime = 0;
};

#endif // BEHAVIOR_H
