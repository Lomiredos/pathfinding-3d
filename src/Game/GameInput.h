#pragma once

#include "Player.h"

class GameInput
{
private:
    struct Tuning
    {
        float moveDeadZone = 0.3f;
        float rotateDeadZone = 0.5f;
    };

    Tuning m_tuning;

    int m_lastRotateStick = 0;

public:
    Direction readDirection() const;

    bool wantToDash() const;
    int readCameraRotation();
    bool isClearTreatsPressed() const;
    bool isActionPressed() const;
};
