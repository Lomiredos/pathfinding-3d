#include "pch.h"
#include "EnemyManager.h"

#include <cmath>

void EnemyManager::spawn(const Level& _level)
{
    for (int i = 0; i < m_tuning.count; i++)
    {
        Enemy* enemy = new Enemy;
        enemy->CreateEnemy(_level.cellSize());
        m_enemies.push_back(enemy);
    }
}

void EnemyManager::update(Level& _level, const XMFLOAT3 _playerPos)
{
    for (Enemy* enemy : m_enemies) {
        XMFLOAT3 enemyPos = enemy->GetEntity()->transform.pos;

        if (_level.grid() == nullptr)
            return;

        Node<GCell>* cell =  &_level.grid()->map[_playerPos.x + _playerPos.z *_level.size()];
        Node<GCell>* enemycell = &_level.grid()->map[enemyPos.x + enemyPos.z * _level.size()];
        Node<GCell>* end = pf::GetPath(cell, enemycell);

        for (int i = 0; i < enemy->GetSpotDist();i++) {
            if (end->data->height > cell->data->height) {
                enemy->BackToPatrol();
                enemy->Update();
                followGround(*enemy, _level);
                return;
            }
            if (end->from != nullptr) {
                end = end->from;
                continue;
            }
            enemy->Target(cell);
            enemy->Update();
            followGround(*enemy, _level);
            return;
        }

        enemy->BackToPatrol();
        enemy->Update();
        followGround(*enemy, _level);
    }
}

void EnemyManager::clear()
{
    for (Enemy* enemy : m_enemies)
    {
        cpuEngine.Release(enemy->GetEntity());
        enemy->Delete();
        delete enemy;
    }
    m_enemies.clear();
}

void EnemyManager::respawn(const Level& _level)
{
    clear();
    spawn(_level);
}

void EnemyManager::followGround(Enemy& _enemy, const Level& _level)
{
    XMFLOAT3& pos = _enemy.GetEntity()->transform.pos;
    int col = (int)std::lround(pos.x / _level.cellSize());
    int row = (int)std::lround(pos.z / _level.cellSize());
    if (col < 0 || col >= _level.size() || row < 0 || row >= _level.size())
        return;

    pos.y = _level.cell(col + row * _level.size()).top() + m_tuning.radius;
}
