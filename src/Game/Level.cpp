#include "pch.h"
#include "Level.h"

#include <limits>

int Level::build()
{
    m_grid.setMaxHeight(m_tuning.maxStepHeight);
    placeStairs();
    int spawn = findFloorNear(m_grid.size / 2, m_grid.size / 2);
    m_grid.connectAll(spawn);
    createCellEntities();
    m_edges.build(*this);
    return spawn;
}

void Level::destroy()
{
    m_edges.destroy();
    for (Node<GCell>& node : m_grid.map)
    {
        cpuEngine.Release(node.data->entity);
        delete(node.data);
    }
    m_grid.map.clear();
}

int Level::rebuild()
{
    destroy();
    m_dropped.clear();
    m_grid = Grid<GCell>(m_grid.size);
    return build();
}

void Level::update(float _dt)
{
    for (Node<GCell>& node : m_grid.map)
        node.data->update(_dt);
}

void Level::placeStairs()
{
    std::vector<int> stairs;
    for (int row = 1; row < m_grid.size - 1; row++)
        for (int col = 1; col < m_grid.size - 1; col++)
            if (isStair(col, row) && (float)rand() / (RAND_MAX + 1.f) < m_tuning.stairChance)
                stairs.push_back(col + row * m_grid.size);

    for (int i : stairs)
        cell(i).height = m_tuning.stairHeight;

    m_grid.resetNeighbors();
}

bool Level::isStair(int _col, int _row) const
{
    auto heightAt = [&](int _c, int _r) { return cell(_c + _r * m_grid.size).height; };

    if (heightAt(_col, _row) != 1.f)
        return false;

    float west = heightAt(_col - 1, _row);
    float east = heightAt(_col + 1, _row);
    float south = heightAt(_col, _row - 1);
    float north = heightAt(_col, _row + 1);

    return (west == 0.f && east == 1.f) || (east == 0.f && west == 1.f)
        || (south == 0.f && north == 1.f) || (north == 0.f && south == 1.f);
}

void Level::createCellEntities()
{
    for (int i = 0; i < cellCount(); i++)
    {
        GCell& c = cell(i);
        XMFLOAT3 pos = indexToWorld(i);

        cpu_entity* e = cpuEngine.CreateEntity();
        e->pMesh = &m_assets->cube;
        e->pMaterial = &m_assets->groundMaterial;
        e->transform.sca.x = m_tuning.cellSize;
        e->transform.sca.y = std::max(c.height, m_tuning.minCellThickness);
        e->transform.sca.z = m_tuning.cellSize;
        e->transform.SetPosition(pos.x, c.height - e->transform.sca.y / 2, pos.z);
        c.entity = e;
    }
}

void Level::drop(int _index, float _speed)
{
    cell(_index).vel = { 0.f, -_speed, 0.f };
    m_dropped.push_back(_index);
    m_edges.build(*this);
}

void Level::dropAll(float _minSpeed, float _maxSpeed)
{
    for (int i = 0; i < cellCount(); i++)
    {
        if (cell(i).vel.y != 0.f)
            continue;
        float t = (float)rand() / RAND_MAX;
        cell(i).vel = { 0.f, -(_minSpeed + (_maxSpeed - _minSpeed) * t), 0.f };
        m_dropped.push_back(i);
    }
    m_edges.build(*this);
}

int Level::findFloorNear(int _col, int _row) const
{
    int best = _col + _row * m_grid.size;
    int bestDist = std::numeric_limits<int>::max();

    for (int r = 0; r < m_grid.size; r++)
    {
        for (int c = 0; c < m_grid.size; c++)
        {
            if (m_grid.map[c + r * m_grid.size].data->height != 0.f)
                continue;

            int dist = (c - _col) * (c - _col) + (r - _row) * (r - _row);
            if (dist < bestDist)
            {
                bestDist = dist;
                best = c + r * m_grid.size;
            }
        }
    }
    return best;
}

float Level::highestTop() const
{
    float highest = -std::numeric_limits<float>::infinity();
    for (int i = 0; i < cellCount(); i++)
        highest = std::max(highest, cell(i).top());
    return highest;
}

XMFLOAT3 Level::indexToWorld(int _index) const
{
    int col = _index % m_grid.size;
    int row = _index / m_grid.size;
    float x = col * m_tuning.cellSize;
    float z = row * m_tuning.cellSize;
    return { x, 0.f, z };
}

XMFLOAT3 Level::center() const
{
    return { m_grid.size / 2.f, 0.f, m_grid.size / 2.f };
}
