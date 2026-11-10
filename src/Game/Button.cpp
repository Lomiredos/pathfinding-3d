#include "pch.h"
#include "Button.h"

Button::Button(cpu_mesh* _mesh, cpu_material* _mat)
{
    m_entity = cpuEngine.CreateEntity();

    m_entity->pMesh = _mesh;
    m_entity->pMaterial = _mat;
}
