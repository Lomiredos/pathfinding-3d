#include "pch.h"
#include "ExitPortal.h"

#include <cmath>

void ExitPortal::open(int _index, Level& _level)
{
    m_index = _index;
    m_time = 0.f;
    _level.cell(_index).entity->pMaterial = &m_assets->exitMaterial;

    XMFLOAT3 pos = _level.indexToWorld(_index);
    createRings(pos);
    createEmitter(pos);
}

void ExitPortal::update(float _dt, const Level& _level)
{
    if (!isOpen())
        return;

    m_time += _dt;
    float groundY = _level.cell(m_index).top();
    updateRings(_dt, groundY);
    m_emitter->pos.y = groundY;
    updatePulse();
}

void ExitPortal::close()
{
    for (cpu_entity*& ring : m_rings)
    {
        if (ring != nullptr)
            cpuEngine.Release(ring);
        ring = nullptr;
    }

    if (m_emitter != nullptr)
        cpuEngine.Release(m_emitter);
    m_emitter = nullptr;

    m_assets->exitMaterial.color = CPU_WHITE;
    m_index = -1;
}

void ExitPortal::createRings(const XMFLOAT3& _pos)
{
    for (int i = 0; i < RING_COUNT; i++)
    {
        cpu_entity* e = cpuEngine.CreateEntity();
        e->pMesh = &m_assets->ring;
        e->pMaterial = &m_assets->ringMaterial;
        e->transform.SetPosition(_pos.x, _pos.y, _pos.z);
        m_rings[i] = e;
        m_ringPhases[i] = (float)i / RING_COUNT;
    }
}

void ExitPortal::createEmitter(const XMFLOAT3& _pos)
{
    m_emitter = cpuEngine.CreateParticleEmitter();
    m_emitter->blend = CPU_PARTICLE_INTENSITY;
    m_emitter->pos = _pos;
    m_emitter->dir = { 0.f, 1.f, 0.f };

    const Tuning::Emitter& tuning = m_tuning.emitter;
    m_emitter->rate = tuning.rate;
    m_emitter->spread = tuning.spread;
    m_emitter->spawnRadius = tuning.spawnRadius;
    m_emitter->speedMin = tuning.speedMin;
    m_emitter->speedMax = tuning.speedMax;
    m_emitter->durationMin = tuning.durationMin;
    m_emitter->durationMax = tuning.durationMax;
    m_emitter->colorMin = tuning.colorMin;
    m_emitter->colorMax = tuning.colorMax;
}

void ExitPortal::updateRings(float _dt, float _groundY)
{
    for (int i = 0; i < RING_COUNT; i++)
    {
        float& phase = m_ringPhases[i];
        phase += _dt / m_tuning.ringDuration;
        phase -= floorf(phase);

        cpu_transform& transform = m_rings[i]->transform;
        transform.pos.y = _groundY + phase * m_tuning.ringHeight;
        float scale = 1.f - m_tuning.ringShrink * phase;
        transform.sca = { scale, 1.f, scale };
    }
}

void ExitPortal::updatePulse()
{
    float pulse = m_tuning.pulseBase + m_tuning.pulseAmplitude * sinf(m_time * m_tuning.pulseSpeed);
    m_assets->exitMaterial.color = { pulse, pulse, pulse };
}
