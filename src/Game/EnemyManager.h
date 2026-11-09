#pragma once

#include "Enemy.h"
#include "Level.h"

#include <vector>

class EnemyManager
{
private:
    struct Tuning
    {
        int count = 1;
        float radius = 0.5f;
    };

    Tuning m_tuning;

    std::vector<Enemy*> m_enemies;

    void followGround(Enemy& _enemy, const Level& _level);

public:
    void spawn(const Level& _level);
    void update(Level& _level, const XMFLOAT3 _playerPos);
    void clear();
    void respawn(const Level& _level);
};
