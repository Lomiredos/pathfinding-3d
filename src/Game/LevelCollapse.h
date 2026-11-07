#pragma once

#include "Level.h"

#include <vector>

class LevelCollapse
{
private:
    struct Tuning
    {
        float interval = 0.05f;
        float fallSpeed = 7.f;
    };

    Tuning m_tuning;

    std::vector<int> m_pending;
    int m_ringSide = 0;
    int m_gridSize = 0;
    float m_timer = 0.f;

    void queueNextRing();
    void dropRandomPending(Level& _level);
    int toIndex(int _row, int _col) const { return _row * m_gridSize + _col; }

public:
    void start(int _gridSize);
    void update(float _dt, Level& _level);
    void stop();
};
