#pragma once

#include "../pf-grid/Grid.h"
#include "GCell.h"
#include "GameAssets.h"
#include "LevelEdges.h"

class Level
{
private:
    struct Tuning
    {
        int gridSize = 20;
        float cellSize = 1.f;
        float minCellThickness = 0.2f;
        float maxStepHeight = 0.75f;
        float stairHeight = 0.5f;
        float stairChance = 0.5f;
    };

    Tuning m_tuning;

    Grid<GCell> m_grid{ m_tuning.gridSize };
    GameAssets* m_assets = nullptr;
    LevelEdges m_edges;
    std::vector<int> m_dropped;

    void createCellEntities();
    void placeStairs();
    bool isStair(int _col, int _row) const;

public:
    void init(GameAssets* _assets) { m_assets = _assets; m_edges.init(_assets); }

    int build(); //return spawnIndex
    void destroy();
    int rebuild(); //return spawnIndex (v2)
    void update(float _dt);

    void drop(int _index, float _speed);
    void dropAll(float _minSpeed, float _maxSpeed);
    std::vector<int> takeDropped() { return std::move(m_dropped); }

    int findFloorNear(int _col, int _row) const;
    float highestTop() const;
    XMFLOAT3 indexToWorld(int _index) const;
    XMFLOAT3 center() const;

    GCell& cell(int _index) { return *m_grid.map[_index].data; }
    const GCell& cell(int _index) const { return *m_grid.map[_index].data; }
    Grid<GCell>* grid() { return &m_grid; }
    const Grid<GCell>* grid() const { return &m_grid; }
    int size() const { return m_grid.size; }
    int cellCount() const { return m_grid.size * m_grid.size; }
    float cellSize() const { return m_tuning.cellSize; }
    float minCellThickness() const { return m_tuning.minCellThickness; }
};
