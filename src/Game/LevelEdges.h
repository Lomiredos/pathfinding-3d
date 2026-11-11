#pragma once

class Level;
struct GameAssets;

class LevelEdges
{
private:
    struct Tuning
    {
        float thickness = 0.03f;
    };

    Tuning m_tuning;

    cpu_mesh m_mesh;
    cpu_entity* m_entity = nullptr;
    GameAssets* m_assets = nullptr;

    float heightAt(const Level& _level, int _col, int _row) const;
    void addEdge(XMFLOAT3 _a, XMFLOAT3 _b);
    void addSide(XMFLOAT3 _a, XMFLOAT3 _b, float _base);
    void addCorner(float _x, float _z, float _top, float _bottom, float _sideA, float _sideB);

public:
    void init(GameAssets* _assets) { m_assets = _assets; }

    void build(const Level& _level);
    void destroy();
};
