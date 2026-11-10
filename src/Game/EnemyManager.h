#pragma once

#include "Enemy.h"
#include "Level.h"
#include "Player.h"

#include <vector>

class EnemyManager
{
private:
    struct Tuning
    {
        int count = 4;
        float radius = 0.5f;
        float killDist = 0.7f;
        float killHeight = 1.f;
    };

    Tuning m_tuning;
    GameAssets* m_assets = nullptr;

    std::vector<Enemy*> m_enemies;
    bool m_showVision = true;

    void followGround(Enemy& _enemy, const Level& _level);
    Node<GCell>* nodeAt(Level& _level, const XMFLOAT3& _pos);

public:
    void init(GameAssets* _assets) { m_assets = _assets; }

    void spawn(const Level& _level);
    void update(Level& _level, const Player& _player);
    void clear();
    void respawn(const Level& _level);

    bool touches(const XMFLOAT3& _pos) const;
    void hearNoise(Level& _level, const XMFLOAT3& _pos);
    void toggleVision() { m_showVision = !m_showVision; }
};
