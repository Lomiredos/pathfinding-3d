#pragma once

#include "../pf-grid/Grid.h"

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
    Direction m_dir = Direction::Count;

    const Grid<GCell>* m_grid;
    float m_cellSize;
    float m_speed = 0.f;

    XMFLOAT2 m_target;

public:
    Player(cpu_mesh* _mesh, const Grid<GCell>* _grid, float _cellSize, float _x, float _z)
    {
        m_entity = cpuEngine.CreateEntity();
        m_entity->pMesh = _mesh;
        m_grid = _grid;
        m_cellSize = _cellSize;
        m_entity->transform.pos = { _x, 0.5f, _z};
        m_target = {_x, _z};
    }

    ~Player() = default;

    bool tryDir(int _index, Direction _d);

    void changeDir(int _index);

    void update(float _dt);

    void setLastDir(Direction _d);

    bool isMoving() const { return m_speed > 0.f; }

    int currentIndex() const;

    XMFLOAT2 GetWorldPos() { return { m_entity->transform.pos.x, m_entity->transform.pos.z }; }

    friend class App;
};
