#include "pch.h"
#include "LevelEdges.h"

#include <limits>

namespace
{
    constexpr float VOID_HEIGHT = -std::numeric_limits<float>::infinity();
}

void LevelEdges::build(const Level& _level)
{
    m_mesh.Clear();

    const int size = _level.size();
    const float half = _level.cellSize() / 2.f;

    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            float h = heightAt(_level, col, row);
            if (h == VOID_HEIGHT)
                continue;

            float bottom = h - std::max(h, _level.minCellThickness());
            XMFLOAT3 c = _level.indexToWorld(col + row * size);
            float x0 = c.x - half;
            float x1 = c.x + half;
            float z0 = c.z - half;
            float z1 = c.z + half;

            float west = heightAt(_level, col - 1, row);
            float east = heightAt(_level, col + 1, row);
            float south = heightAt(_level, col, row - 1);
            float north = heightAt(_level, col, row + 1);

            if (west < h) addSide({ x0, h, z0 }, { x0, h, z1 }, std::max(west, bottom));
            if (east < h) addSide({ x1, h, z0 }, { x1, h, z1 }, std::max(east, bottom));
            if (south < h) addSide({ x0, h, z0 }, { x1, h, z0 }, std::max(south, bottom));
            if (north < h) addSide({ x0, h, z1 }, { x1, h, z1 }, std::max(north, bottom));

            addCorner(x0, z0, h, bottom, west, south);
            addCorner(x1, z0, h, bottom, east, south);
            addCorner(x0, z1, h, bottom, west, north);
            addCorner(x1, z1, h, bottom, east, north);
        }
    }

    if (m_mesh.vertices.empty())
    {
        destroy();
        return;
    }

    m_mesh.CalculateBoundingVolumes();

    if (m_entity == nullptr)
    {
        m_entity = cpuEngine.CreateEntity();
        m_entity->pMesh = &m_mesh;
        m_entity->pMaterial = &m_assets->edgeMaterial;
        m_entity->transform.SetPosition(0.f, 0.f, 0.f);
    }
}

void LevelEdges::destroy()
{
    if (m_entity == nullptr)
        return;
    cpuEngine.Release(m_entity);
    m_entity = nullptr;
    m_mesh.Clear();
}

float LevelEdges::heightAt(const Level& _level, int _col, int _row) const
{
    if (_col < 0 || _row < 0 || _col >= _level.size() || _row >= _level.size())
        return VOID_HEIGHT;

    const GCell& c = _level.cell(_col + _row * _level.size());
    if (c.vel.y != 0.f)
        return VOID_HEIGHT;
    return c.height;
}

void LevelEdges::addSide(XMFLOAT3 _a, XMFLOAT3 _b, float _base)
{
    addEdge(_a, _b);
    _a.y = _base;
    _b.y = _base;
    addEdge(_a, _b);
}

void LevelEdges::addCorner(float _x, float _z, float _top, float _bottom, float _sideA, float _sideB)
{
    if (_sideA >= _top || _sideB >= _top)
        return;
    float from = std::max(std::max(_sideA, _sideB), _bottom);
    addEdge({ _x, from, _z }, { _x, _top, _z });
}

void LevelEdges::addEdge(XMFLOAT3 _a, XMFLOAT3 _b)
{
    const float t = m_tuning.thickness;
    XMFLOAT3 lo = { std::min(_a.x, _b.x) - t, std::min(_a.y, _b.y) - t, std::min(_a.z, _b.z) - t };
    XMFLOAT3 hi = { std::max(_a.x, _b.x) + t, std::max(_a.y, _b.y) + t, std::max(_a.z, _b.z) + t };

    XMFLOAT3 p0 = { lo.x, lo.y, lo.z };
    XMFLOAT3 p1 = { hi.x, lo.y, lo.z };
    XMFLOAT3 p2 = { hi.x, hi.y, lo.z };
    XMFLOAT3 p3 = { lo.x, hi.y, lo.z };
    XMFLOAT3 p4 = { lo.x, lo.y, hi.z };
    XMFLOAT3 p5 = { hi.x, lo.y, hi.z };
    XMFLOAT3 p6 = { hi.x, hi.y, hi.z };
    XMFLOAT3 p7 = { lo.x, hi.y, hi.z };
    XMFLOAT3 color = CPU_WHITE;

    m_mesh.AddFace(p0, p1, p2, p3, color);
    m_mesh.AddFace(p4, p7, p6, p5, color);
    m_mesh.AddFace(p1, p5, p6, p2, color);
    m_mesh.AddFace(p4, p0, p3, p7, color);
    m_mesh.AddFace(p3, p2, p6, p7, color);
    m_mesh.AddFace(p4, p5, p1, p0, color);
}
