#pragma once

#include "../pf-grid/Grid.h"
#include "GCell.h"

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
    struct Tuning
    {
        float speed = 5.f;
        float radius = 0.5f;
    };

    Tuning m_tuning;

    cpu_entity* m_entity;

    Direction m_lastInput = Direction::Count;
    Direction m_dir = Direction::Count;

    const Grid<GCell>* m_grid;
    float m_cellSize;
    float m_speed = 0.f;

    XMFLOAT2 m_target;

    int m_fromIndex;
    int m_toIndex;

    bool canStep(int _from, int _to) const;
    void updateHeight();

public:
    Player(cpu_mesh* _mesh, const Grid<GCell>* _grid, float _cellSize, float _x, float _z)
    {
        m_entity = cpuEngine.CreateEntity();
        m_entity->pMesh = _mesh;
        m_grid = _grid;
        m_cellSize = _cellSize;
        m_entity->transform.pos = { _x, m_tuning.radius, _z};
        m_target = {_x, _z};
        m_fromIndex = m_toIndex = currentIndex();
    }

    ~Player() = default;

    bool tryDir(int _index, Direction _d);

    void changeDir(int _index);

    void update(float _dt);

    void setLastDir(Direction _d);

    void reset(float _x, float _z);

    bool isMoving() const { return m_speed > 0.f; }

    int currentIndex() const;

    void setPosition(const XMFLOAT3& _p) { m_entity->transform.pos = _p; }

    XMFLOAT3 GetPosition() const { return m_entity->transform.pos; }

    float GetHeight() const { return m_entity->transform.pos.y; }

    XMFLOAT2 GetWorldPos() { return { m_entity->transform.pos.x, m_entity->transform.pos.z }; }

};
