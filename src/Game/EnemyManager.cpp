#include "pch.h"
#include "EnemyManager.h"

#include <cmath>

void EnemyManager::spawn(Level& _level)
{
    if (m_agents == nullptr)
        m_agents = new AgentManager<GCell>(_level.grid());

    for (int i = 0; i < m_tuning.count; i++)
    {
        Enemy* enemy = new Enemy;
        enemy->CreateEnemy(_level, i, m_assets, m_agents);
        m_enemies.push_back(enemy);
    }
}

void EnemyManager::update(Level& _level, const Player& _player)
{
    EnemyContext context;
    context.playerNode = nodeAt(_level, _player.GetPosition());

    std::vector<int> dropped = _level.takeDropped();
    if (m_agents && dropped.empty() == false)
        m_agents->collapse(dropped);

    for (Enemy* enemy : m_enemies)
        enemy->Update(context);

    if (m_agents)
        m_agents->update(cpuTime.delta);

    for (Enemy* enemy : m_enemies)
    {
        enemy->SyncFromAgent();
        followGround(*enemy, _level);
        enemy->UpdateMarks();
        enemy->UpdateVision(m_showVision);
    }
}

Node<GCell>* EnemyManager::nodeAt(Level& _level, const XMFLOAT3& _pos)
{
    int col = (int)std::lround(_pos.x / _level.cellSize());
    int row = (int)std::lround(_pos.z / _level.cellSize());
    if (col < 0 || col >= _level.size() || row < 0 || row >= _level.size())
        return nullptr;

    return &_level.grid()->map[col + row * _level.size()];
}

void EnemyManager::clear()
{
    for (Enemy* enemy : m_enemies)
    {
        cpuEngine.Release(enemy->GetEntity());
        cpuEngine.Release(enemy->GetAlertEntity());
        cpuEngine.Release(enemy->GetQuestionEntity());
        cpuEngine.Release(enemy->GetAngerEntity());
        cpuEngine.Release(enemy->GetVisionEntity());
        delete enemy;
    }
    m_enemies.clear();
    if (m_agents)
        m_agents->clear();
}

void EnemyManager::respawn(Level& _level)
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

bool EnemyManager::touches(const XMFLOAT3& _pos) const
{
    for (Enemy* enemy : m_enemies)
    {
        const XMFLOAT3& pos = enemy->GetEntity()->transform.pos;
        float dx = pos.x - _pos.x;
        float dz = pos.z - _pos.z;

        if (std::fabs(pos.y - _pos.y) > m_tuning.killHeight)
            continue;

        if (dx * dx + dz * dz < m_tuning.killDist * m_tuning.killDist)
            return true;
    }
    return false;
}

void EnemyManager::hearNoise(Level& _level, const XMFLOAT3& _pos)
{
    Node<GCell>* source = nodeAt(_level, _pos);

    for (Enemy* enemy : m_enemies)
        enemy->HearNoise(source);
}
