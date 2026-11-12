#include "pch.h"
#include "Button.h"

Button::Button(cpu_mesh& _mesh, cpu_material& _mat, std::function<void()> _func, int _id)
{
    m_entity = cpuEngine.CreateEntity();

    m_entity->pMesh = &_mesh;
    m_entity->pMaterial = &_mat;
    m_entity->transform.sca.x = 10.0f;
    m_entity->transform.sca.z = 0.4f;
    m_callBack = _func;

    m_back = cpuEngine.CreateEntity();
    m_back->pMesh = &_mesh;
    m_back->pMaterial = &m_backMat;

    m_id = _id;
    SyncBack();
}

XMFLOAT2 Button::GetPosition(float _x, float _y)
{
    return XMFLOAT2(m_entity->transform.pos.x + m_entity->transform.sca.x * _x, m_entity->transform.pos.y + m_entity->transform.sca.y * _y);
}

void Button::Update(float _x, float _y)
{
    cpu_ray ray;
    cpuEngine.GetCursorRay(ray);

    m_entity->transform.SetYPR(-ray.dir.x, ray.dir.y, 0.0f);
    SyncBack();
}

void Button::Place(float _x, float _y, float _z)
{
    m_entity->transform.SetPosition(_x, _y, _z);
    SyncBack();
}

void Button::SyncBack()
{
    cpu_transform& f = m_entity->transform;
    cpu_transform& b = m_back->transform;

    if (m_hasBack == false)
        return;

    m_backMat.color = m_entity->pMaterial->color;
    m_back->depth = m_entity->depth;

    const float border = f.sca.y * 0.15f;
    const float offset = f.sca.z * 0.5f;

    b.SetRotation(f);
    b.sca = {f.sca.x + border, f.sca.y + border, f.sca.z};
    b.SetPosition(f.pos.x + f.dir.x * offset, f.pos.y + f.dir.y * offset, f.pos.z + f.dir.z * offset);
    b.ResetFlags();
}

void Button::SetEnabled(bool _enabled)
{
    m_isEnabled = _enabled;
    m_entity->visible = _enabled;
    m_entity->active = _enabled;
    m_back->visible = _enabled && m_hasBack;
    m_back->active = _enabled && m_hasBack;
}

void Button::onClick()
{
    m_callBack();
}
