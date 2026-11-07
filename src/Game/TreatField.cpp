#include "pch.h"
#include "TreatField.h"

void TreatField::spawnOnFloor(const Level& _level)
{
    for (int i = 0; i < _level.cellCount(); i++)
    {
        if (_level.cell(i).height > m_tuning.floorThreshold)
            continue;

        XMFLOAT3 pos = _level.indexToWorld(i);
        cpu_entity* e = cpuEngine.CreateEntity();
        e->pMesh = &m_assets->treat;
        e->transform.SetPosition(pos.x, m_tuning.hoverHeight, pos.z);
        m_treats.push_back({ i, e });
    }
}

bool TreatField::collectAt(int _index)
{
    int found = find(_index);
    if (found == -1)
        return false;

    cpuEngine.Release(m_treats[found].entity);
    m_treats.erase(m_treats.begin() + found);
    return true;
}

void TreatField::clear()
{
    for (Treat& treat : m_treats)
        cpuEngine.Release(treat.entity);
    m_treats.clear();
}

int TreatField::find(int _index) const
{
    for (size_t i = 0; i < m_treats.size(); i++)
    {
        if (m_treats[i].index == _index)
            return (int)i;
    }
    return -1;
}
