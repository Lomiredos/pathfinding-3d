#pragma once

#include "GameCamera.h"
#include "EnemyManager.h"
#include "Level.h"
#include "Player.h"
#include "TreatField.h"

class LevelTransition
{
private:
    enum class Phase
    {
        Rise,
        Arrive
    };

    struct Tuning
    {
        float startVelocity = 3.f;
        float acceleration = 40.f;
        float spinDuration = 0.5f;
        float followDelay = 0.5f;
        float spinRelaunchProgress = 0.5f;
        float arriveMinDuration = 0.8f;
        float arriveMaxDuration = 3.f;
        float depth = -40.f;
        float dropMinSpeed = 6.f;
        float dropMaxSpeed = 13.f;
        float voidGap = 90.f;
        float landingY = 0.5f;
    };

    Tuning m_tuning;

    Player* m_player = nullptr;
    Level* m_level = nullptr;
    GameCamera* m_camera = nullptr;
    TreatField* m_treats = nullptr;
    EnemyManager* m_enemies = nullptr;

    Phase m_phase = Phase::Rise;
    float m_timer = 0.f;
    float m_velocity = 0.f;
    XMFLOAT3 m_pos{ 0.f, 0.f, 0.f };
    float m_arriveStartY = 0.f;
    float m_arriveDuration = 1.f;

    bool updateRise(float _dt);
    bool updateArrive(float _dt);
    void keepSpinning();
    bool isOldLevelOutOfSight() const;
    void swapLevel();
    void slowDownSpin();
    void land();

public:
    void init(Player* _player, Level* _level, GameCamera* _camera, TreatField* _treats, EnemyManager* _enemies);

    void start();
    bool update(float _dt);
};
