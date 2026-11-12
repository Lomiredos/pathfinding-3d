#pragma once
#include "../cpu-engine/cpu_entity.h"

#include <functional>

class Button
{
private:
    cpu_entity* m_entity;

    std::function<void()> m_callBack;

public:
    Button(cpu_mesh* _mesh, cpu_material* _mat, std::function<void()> _func);

    void Update(float _x, float _y);
    void Place(float _x, float _y, float _z);
    void onClick(float _x, float _y);

};

