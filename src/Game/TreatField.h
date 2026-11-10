#pragma once

#include "GameAssets.h"
#include "Level.h"

#include <vector>

class TreatField
{
private:

    struct Treat
    {
        int index;
        cpu_entity* entity;
    };

    struct Tuning
    {
        float floorThreshold = 0.1f;
        float hoverHeight = 0.5f;
        float treatSpawnChance = 0.5f;
    };

    Tuning m_tuning;

    std::vector<Treat> m_treats;
    GameAssets* m_assets = nullptr;

    int find(int _index) const;

public:
    void init(GameAssets* _assets);

    void spawnOnFloor(const Level& _level);
    bool collectAt(int _index);
    void clear();
    bool isEmpty() const { return m_treats.empty(); }
};
