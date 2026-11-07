#include "pch.h"
#include "LevelCollapse.h"

void LevelCollapse::start(int _gridSize)
{
    stop();
    m_gridSize = _gridSize;
    m_ringSide = _gridSize;
    queueNextRing();
}

void LevelCollapse::stop()
{
    m_pending.clear();
    m_ringSide = 0;
    m_timer = 0.f;
}

void LevelCollapse::update(float _dt, Level& _level)
{
    if (m_pending.empty())
    {
        queueNextRing();
        return;
    }

    if (m_timer < m_tuning.interval)
    {
        m_timer += _dt;
        return;
    }

    m_timer -= m_tuning.interval;
    dropRandomPending(_level);
}

void LevelCollapse::queueNextRing()
{
    if (m_ringSide <= 0)
        return;

    int first = (m_gridSize - m_ringSide) / 2;
    int last = first + m_ringSide - 1;

    for (int c = first; c <= last; c++)
    {
        m_pending.push_back(toIndex(first, c));
        if (last != first)
            m_pending.push_back(toIndex(last, c));
    }

    for (int r = first + 1; r < last; r++)
    {
        m_pending.push_back(toIndex(r, first));
        m_pending.push_back(toIndex(r, last));
    }

    m_ringSide -= 2;
}

void LevelCollapse::dropRandomPending(Level& _level)
{
    int pick = rand() % m_pending.size();
    _level.drop(m_pending[pick], m_tuning.fallSpeed);
    m_pending.erase(m_pending.begin() + pick);
}
