#pragma once

#include "CameraOrbit.h"
#include "CameraShake.h"
#include "Player.h"

class GameCamera
{
private:
    struct Tuning
    {
        float distance = 20.f;
        float height = 15.f;
        float baseFOV = 0.7f;
        float dashFOV = 1000.f;
        float followHeight = 10.f;
        float followDistance = 10.f;
    };

    Tuning m_tuning;

    CameraOrbit m_orbit;
    CameraShake m_shake;
    XMFLOAT3 m_target{ 0.f, 0.f, 0.f };

public:
    void exitUpdate(float _dt);
    void gameUpdate(float _dt, const XMFLOAT3& _playerPos);
    void place();
    void neutralAt(const XMFLOAT3& _pos);


    void setTarget(const XMFLOAT3& _target) { m_target = _target; }
    const XMFLOAT3& target() const { return m_target; }

    CameraOrbit& orbit() { return m_orbit; }
    CameraShake& shake() { return m_shake; }

    Direction toCameraDir(Direction _d) const;
    XMFLOAT3 forward() const;

    void setDashing(bool _state);
};
