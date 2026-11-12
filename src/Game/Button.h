#pragma once
#include "../cpu-engine/cpu_entity.h"

#include <functional>

class Button
{
private:
    std::function<void()> m_callBack;
    int m_id;

public:
    Button(cpu_mesh* _mesh, cpu_material* _mat, std::function<void()> _func, int _id);
    cpu_entity* m_entity;
    bool m_isEnabled = true;

    XMFLOAT2 GetPosition(float _x = 0.5f, float _y = 0.5f);
    int GetId() { return m_id; }

    void Update(float _x, float _y);
    void Place(float _x, float _y, float _z);
    void onClick();

};

