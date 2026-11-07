#include "pch.h"
#include "GameCamera.h"

void GameCamera::update(float _dt)
{
    m_orbit.update(_dt);
    place();
}

void GameCamera::place()
{
    const XMFLOAT3& shake = m_shake.offset();
    XMFLOAT3 lookAt = { m_target.x + shake.x, m_target.y + shake.y, m_target.z + shake.z };
    XMFLOAT3 center = { lookAt.x, lookAt.y + m_tuning.height, lookAt.z };
    XMFLOAT3 axis = { 0.f, 1.f, 0.f };

    cpu_camera* cam = cpuEngine.GetCamera();
    cam->transform.OrbitAroundAxis(center, axis, m_tuning.distance, -m_orbit.angle());
    cam->transform.LookAt(lookAt.x, lookAt.y, lookAt.z);
}

Direction GameCamera::toCameraDir(Direction _d) const
{
    if (_d == Direction::Count)
        return _d;
    return (Direction)(((int)_d + m_orbit.side()) % (int)Direction::Count);
}

XMFLOAT3 GameCamera::forward() const
{
    return cpuEngine.GetCamera()->transform.dir;
}
