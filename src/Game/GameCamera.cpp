#include "pch.h"
#include "GameCamera.h"

void GameCamera::exitUpdate(float _dt)
{
    m_orbit.update(_dt);
    place();
}

void GameCamera::gameUpdate(float _dt, const XMFLOAT3& _playerPos)
{
    const XMFLOAT3& shake = m_shake.offset();
    XMFLOAT3 lookAt = { _playerPos.x + shake.x, _playerPos.y + shake.y, _playerPos.z + shake.z };

    cpu_camera* cam = cpuEngine.GetCamera();
    cam->transform.pos.x = lookAt.x;
    cam->transform.pos.y = lookAt.y + m_tuning.followHeight;
    cam->transform.pos.z = lookAt.z - m_tuning.followDistance;
    cam->transform.LookAt(lookAt.x, lookAt.y, lookAt.z);
}

void GameCamera::neutralAt(const XMFLOAT3& _pos)
{
    cpu_camera* cam = cpuEngine.GetCamera();
    cam->transform.pos.x = _pos.x;
    cam->transform.pos.y = _pos.y;
    cam->transform.pos.z = _pos.z;

    cam->transform.SetYPR(0.f, 0.f, 0.f);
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

void GameCamera::setDashing(bool _dashing)
{

    cpu_camera* cam = cpuEngine.GetCamera();
    cam->fov = _dashing ? m_tuning.dashFOV : m_tuning.baseFOV;
}
