#pragma once
#include <deque>
#include <vector>

struct GridAgent
{
    enum class State
    {
        Idle,
        Moving,
        Waiting
    };

    int id = -1;
    bool active = true;
    int cell = -1;
    int next = -1;
    float progress = 0.f;
    float speed = 4.f;

    std::vector<int> route;
    int routeIndex = 0;
    int destination = -1;
    bool patrol = false;

    State state = State::Idle;
    int blocker = -1;
    std::deque<int> path;

    std::vector<int> explored;
    std::vector<int> frontier;

    void position(int _size, float& _col, float& _row) const
    {
        _col = (float)(cell % _size);
        _row = (float)(cell / _size);
        if (next == -1)
            return;
        _col += ((float)(next % _size) - _col) * progress;
        _row += ((float)(next / _size) - _row) * progress;
    }
};
