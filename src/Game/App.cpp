#include "pch.h"

App::App()
{
    s_pApp = this;
    CPU_CALLBACK_START(OnStart);
    CPU_CALLBACK_UPDATE(OnUpdate);
    CPU_CALLBACK_EXIT(OnExit);
    CPU_CALLBACK_RENDER(OnRender);
}

App::~App()
{
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void App::createGrid() {

    for (int i = 0; i < m_grid.size; i++) {
        for (int j = 0; j < m_grid.size; j++)
        {
            cpu_entity* e = cpuEngine.CreateEntity();
            e->pMesh = &m_cube;
            e->transform.sca.y = m_grid.map[i + j * m_grid.size].data->height;
            e->transform.SetPosition(j, e->transform.sca.y / 2, i);

            m_grid.map[i + j * m_grid.size].data->entity = e;
        }
    }
}


void App::OnStart()
{
    m_enemy = new Enemy;
    m_enemy->CreateEnemy();

    m_cube.CreateCube(0.5f, CPU_WHITE);

    cpu_camera* cam = cpuEngine.GetCamera();
    cam->transform.SetPosition(m_grid.size / 2, 15.f, -10.f);
    cam->transform.LookAt(m_grid.size / 2, 0.f, m_grid.size / 2);
    createGrid();



}
void App::OnUpdate()
{
    m_enemy->Update();
}

void App::OnExit()
{
    // YOUR CODE HERE
}

void App::OnRender(int pass)
{
    // YOUR CODE HERE
}

void App::MyPixelShader(cpu_ps_io& io)
{
    // YOUR CODE HERE
    io.color = io.p.color;
}
