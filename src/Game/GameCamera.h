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
    };

    Tuning m_tuning;

    CameraOrbit m_orbit;
    CameraShake m_shake;
    XMFLOAT3 m_target{ 0.f, 0.f, 0.f };

public:
    void update(float _dt);
    void place();

    void setTarget(const XMFLOAT3& _target) { m_target = _target; }
    const XMFLOAT3& target() const { return m_target; }

    CameraOrbit& orbit() { return m_orbit; }
    CameraShake& shake() { return m_shake; }

    Direction toCameraDir(Direction _d) const;
    XMFLOAT3 forward() const;
};
