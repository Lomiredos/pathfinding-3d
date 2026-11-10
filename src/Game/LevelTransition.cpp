#include "pch.h"
#include "LevelTransition.h"

#include <algorithm>
#include <cmath>

namespace
{
    float smoothStep(float _t)
    {
        _t = std::clamp(_t, 0.f, 1.f);
        return _t * _t * (3.f - 2.f * _t);
    }

    float easeOutCubic(float _t)
    {
        float inv = 1.f - _t;
        return 1.f - inv * inv * inv;
    }

    XMFLOAT3 lerp(const XMFLOAT3& _a, const XMFLOAT3& _b, float _t)
    {
        return { _a.x + (_b.x - _a.x) * _t, _a.y + (_b.y - _a.y) * _t, _a.z + (_b.z - _a.z) * _t };
    }
}

void LevelTransition::init(Player* _player, Level* _level, GameCamera* _camera, TreatField* _treats, EnemyManager* _enemies)
{
    m_player = _player;
    m_level = _level;
    m_camera = _camera;
    m_treats = _treats;
    m_enemies = _enemies;
}

void LevelTransition::start()
{
    m_phase = Phase::Rise;
    m_timer = 0.f;
    m_pos = m_player->GetPosition();
    m_velocity = m_tuning.startVelocity;

    m_player->setLastDir(Direction::Count);
    m_camera->shake().stop();
    m_level->dropAll(m_tuning.dropMinSpeed, m_tuning.dropMaxSpeed);
}

bool LevelTransition::update(float _dt)
{
    m_timer += _dt;

    bool finished = m_phase == Phase::Rise ? updateRise(_dt) : updateArrive(_dt);

    if (!finished)
        m_player->setPosition(m_pos);

    m_camera->exitUpdate(_dt);
    return finished;
}

bool LevelTransition::updateRise(float _dt)
{
    m_velocity += m_tuning.acceleration * _dt;
    m_pos.y += m_velocity * _dt;

    keepSpinning();
    m_camera->setTarget(lerp(m_level->center(), m_pos, smoothStep(m_timer / m_tuning.followDelay)));

    if (isOldLevelOutOfSight())
        swapLevel();

    return false;
}

bool LevelTransition::updateArrive(float _dt)
{
    float progress = std::min(m_timer / m_arriveDuration, 1.f);
    m_pos.y = m_arriveStartY + (m_tuning.landingY - m_arriveStartY) * easeOutCubic(progress);

    m_camera->setTarget(lerp(m_pos, m_level->center(), smoothStep(progress)));

    if (progress < 1.f || m_camera->orbit().isRotating())
        return false;

    land();
    return true;
}

void LevelTransition::keepSpinning()
{
    CameraOrbit& orbit = m_camera->orbit();
    if (orbit.isRotating() && orbit.progress() < m_tuning.spinRelaunchProgress)
        return;

    orbit.setDuration(m_tuning.spinDuration);
    orbit.rotate(1);
}

bool LevelTransition::isOldLevelOutOfSight() const
{
    return m_pos.y - m_level->highestTop() > m_tuning.voidGap;
}

void LevelTransition::swapLevel()
{
    m_treats->clear();
    int spawn = m_level->rebuild();
    m_treats->spawnOnFloor(*m_level);
    m_enemies->respawn(*m_level);

    XMFLOAT3 spawnPos = m_level->indexToWorld(spawn);
    m_pos = { spawnPos.x, m_tuning.depth, spawnPos.z };
    m_arriveStartY = m_tuning.depth;
    m_arriveDuration = std::clamp(3.f * (m_tuning.landingY - m_tuning.depth) / m_velocity, m_tuning.arriveMinDuration, m_tuning.arriveMaxDuration);
    m_camera->setTarget(m_pos);

    slowDownSpin();

    m_phase = Phase::Arrive;
    m_timer = 0.f;
}

void LevelTransition::slowDownSpin()
{
    CameraOrbit& orbit = m_camera->orbit();
    float distanceToCover = orbit.velocity() * m_arriveDuration / 2.f;
    int quarterTurns = std::max(1, (int)ceilf(distanceToCover / XM_PIDIV2));

    orbit.setDuration(m_arriveDuration);
    orbit.rotate(1, quarterTurns);
}

void LevelTransition::land()
{
    m_camera->orbit().resetDuration();
    m_camera->setTarget(m_level->center());
    m_player->reset(m_pos.x, m_pos.z);
}
