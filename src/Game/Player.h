#pragma once

#include "pf-grid/Grid.h"

enum class Direction {
    Up,
    Left,
    Down,
    Right,
    Count
};



class Player
{
private:
    cpu_entity* m_entity;

    Direction m_lastInput = Direction::Count;

    const Grid<GCell>* m_grid;
    float m_speed = 0.f;

public:

    Player(cpu_mesh* _mesh,const Grid<GCell>* _grid, float _x, float _z) {
        m_entity = cpuEngine.CreateEntity();
        m_entity->pMesh = _mesh;
        m_grid = _grid;
        m_entity->transform.pos = { _x, 0.5f, _z};
    }

    ~Player() = default;

    void changeDir(int _index);

    void update(float _dt);

    void setLastDir(Direction _d);

    XMFLOAT2 GetWorldPos() { return { m_entity->transform.pos.x, m_entity->transform.pos.z }; }

    friend class App;
};

