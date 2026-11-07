#pragma once

#include "GameAssets.h"
#include "Level.h"

class ExitPortal
{
private:

    static constexpr int RING_COUNT = 3;

    struct Tuning
    {
        struct Emitter
        {
            float rate = 0.0003f;
            float spread = 0.05f;
            float spawnRadius = 0.35f;
            float speedMin = 2.f;
            float speedMax = 3.f;
            float durationMin = 0.6f;
            float durationMax = 1.f;
            XMFLOAT3 colorMin{ 0.2f, 0.5f, 1.f };
            XMFLOAT3 colorMax{ 0.6f, 0.9f, 1.f };
        };

        float ringDuration = 1.2f;
        float ringHeight = 2.f;
        float ringShrink = 0.5f;
        float pulseSpeed = 6.f;
        float pulseBase = 0.75f;
        float pulseAmplitude = 0.25f;
        Emitter emitter;
    };

    Tuning m_tuning;

    GameAssets* m_assets = nullptr;
    int m_index = -1;
    cpu_entity* m_rings[RING_COUNT] = {};
    float m_ringPhases[RING_COUNT] = {};
    cpu_particle_emitter* m_emitter = nullptr;
    float m_time = 0.f;

    void createRings(const XMFLOAT3& _pos);
    void createEmitter(const XMFLOAT3& _pos);
    void updateRings(float _dt, float _groundY);
    void updatePulse();

public:
    void init(GameAssets* _assets) { m_assets = _assets; }

    void open(int _index, Level& _level);
    void update(float _dt, const Level& _level);
    void close();

    bool isOpen() const { return m_index != -1; }
    int index() const { return m_index; }
};
