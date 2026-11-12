#include "pch.h"
#include "Button.h"

Button::Button(cpu_mesh* _mesh, cpu_material* _mat, std::function<void()> _func)
{
    m_entity = cpuEngine.CreateEntity();

    m_entity->pMesh = _mesh;
    m_entity->pMaterial = _mat;
    m_callBack = _func;
}

XMFLOAT2 Button::GetPosition(float _x, float _y)
{
    return XMFLOAT2(m_entity->transform.pos.x + m_entity->transform.sca.x * _x, m_entity->transform.pos.y + m_entity->transform.sca.y * _y);
}

void Button::Update(float _x, float _y)
{
    cpu_ray ray;
    cpuEngine.GetCursorRay(ray);

    m_entity->transform.SetYPR(ray.dir.x, ray.dir.y, 0.0f);
}

void Button::Place(float _x, float _y, float _z)
{
    m_entity->transform.SetPosition(_x, _y, _z);
}

void Button::onClick()
{
    m_callBack();
}
