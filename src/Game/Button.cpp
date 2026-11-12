#include "pch.h"
#include "Button.h"

Button::Button(cpu_mesh* _mesh, cpu_material* _mat, std::function<void()> _func)
{
    m_entity = cpuEngine.CreateEntity();

    m_entity->pMesh = _mesh;
    m_entity->pMaterial = _mat;
    m_callBack = _func;
}

void Button::Update(float _x, float _y)
{
    //a capper

    float dtX = m_entity->transform.pos.x - _x;
    float dtY = m_entity->transform.pos.y - _y;

    m_entity->transform.SetYPR(dtX, dtY, 0.0f);
}

void Button::Place(float _x, float _y, float _z)
{
    m_entity->transform.SetPosition(_x, _y, _z);
}

void Button::onClick(float _x, float _y)
{
    if (_x == m_entity->transform.pos.x && _y == m_entity->transform.pos.y)
        m_callBack();
}
