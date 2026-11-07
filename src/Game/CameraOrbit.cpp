#include "pch.h"
#include "CameraOrbit.h"

#include <algorithm>
#include <cmath>

void CameraOrbit::rotate(int _dir, int _quarterTurns)
{
    m_from = m_angle;
    m_startVelocity = isRotating() ? m_velocity : 0.f;
    m_to += _dir * _quarterTurns * XM_PIDIV2;
    m_progress = 0.f;
    m_direction = _dir;
}

void CameraOrbit::update(float _dt)
{
    if (!isRotating())
        return;

    if (m_progress <= 0.f)
        updateSide();

    m_progress = std::min(m_progress + _dt / m_duration, 1.f);
    interpolate();
}

void CameraOrbit::updateSide()
{
    int quarter = (int)lroundf(m_to / XM_PIDIV2);
    m_side = (quarter % 4 + 4) % 4;
}

void CameraOrbit::interpolate()
{
    float s = m_progress;
    float startTangent = m_duration * m_startVelocity;

    float h00 = 2.f * s * s * s - 3.f * s * s + 1.f;
    float h10 = s * s * s - 2.f * s * s + s;
    float h01 = -2.f * s * s * s + 3.f * s * s;
    m_angle = h00 * m_from + h10 * startTangent + h01 * m_to;

    float d00 = 6.f * s * s - 6.f * s;
    float d10 = 3.f * s * s - 4.f * s + 1.f;
    float d01 = -6.f * s * s + 6.f * s;
    m_velocity = (d00 * m_from + d10 * startTangent + d01 * m_to) / m_duration;
}
