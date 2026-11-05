#include "pch.h"

#include <utility>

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
            e->transform.sca.x = m_cellSize;
            e->transform.sca.y = m_grid.map[i + j * m_grid.size].data->height;
            e->transform.sca.z = m_cellSize;
            e->transform.SetPosition(j * m_cellSize, e->transform.sca.y / 2, i * m_cellSize);

            m_grid.map[i + j * m_grid.size].data->entity = e;
        }
    }
}


void App::OnStart()
{
    m_cube.CreateCube(0.5f, CPU_WHITE);
    m_sphere.CreateSphere(0.5f, 5, 5, CPU_RED);

    cpu_camera* cam = cpuEngine.GetCamera();
    cam->transform.SetPosition(m_grid.size / 2, 15.f, -10.f);
    cam->transform.LookAt(m_grid.size / 2, 0.f, m_grid.size / 2);
    createGrid();

    m_font.Create(16);

    m_grid.setMaxHeight(2.5f);
    m_player = new Player(&m_sphere, &m_grid, 10, 10);

}
void App::OnUpdate()
{

    XMFLOAT2 playerWPos = m_player->GetWorldPos();
    std::pair<int, int> playerIPos;

    playerIPos.first  = playerWPos.x / m_cellSize;
    playerIPos.second = playerWPos.y / m_cellSize;

    cpu_input input = cpuInput.GetInstance();
    if (input.IsUpPressed()) {
        m_player->setLastDir(Direction::Up);
    }
    if (input.IsDownPressed()) {
        m_player->setLastDir(Direction::Down);
    }
    if (input.IsLeftPressed()) {
        m_player->setLastDir(Direction::Left);
    }
    if (input.IsRightPressed()) {
        m_player->setLastDir(Direction::Right);
    }


    XMFLOAT2 targetPos = { playerIPos.first * m_cellSize,playerIPos.second * m_cellSize };

    if (XMVectorGetX(XMVector2Length(XMVectorSubtract(XMLoadFloat2(&playerWPos), XMLoadFloat2(&targetPos)))) < 0.1f) {
       m_player->changeDir(playerIPos.first + playerIPos.second * m_grid.size);
    }



    m_player->update(cpuTime.delta);

}

void App::OnExit()
{

    delete(m_player);
   
    // YOUR CODE HERE
}

void App::OnRender(int pass)
{
    XMFLOAT2 playerWPos = m_player->GetWorldPos();
    std::pair<int, int> playerIPos;

    playerIPos.first = playerWPos.x / m_cellSize;
    playerIPos.second = playerWPos.y / m_cellSize;
    int index = playerIPos.first + playerIPos.second * m_grid.size;
    std::string info = CPU_STR(index);
    info += "    " + CPU_STR(m_player->m_grid->map[index].data->height);
    info += '\n';

    switch (m_player->m_lastInput) {
    case (Direction::Up):
        info += CPU_STR(index + m_player->m_grid->size);
        info += "    " + CPU_STR(m_player->m_grid->map[index + m_player->m_grid->size].data->height);
        info += '\n';
        info += CPU_STR(m_player->m_grid->CanCross(index, index + m_player->m_grid->size));
        break;
    case (Direction::Down):
        info += CPU_STR(index - m_player->m_grid->size);
        info += "    " + CPU_STR(m_player->m_grid->map[index - m_player->m_grid->size].data->height);
        info += '\n';
        info += CPU_STR(m_player->m_grid->CanCross(index, index - m_player->m_grid->size));
        break;
    case (Direction::Left):
        info += CPU_STR(index + 1);
        info += "    " + CPU_STR(m_player->m_grid->map[index + 1].data->height);
        info += '\n';
        info += CPU_STR(m_player->m_grid->CanCross(index, index + 1));
        break;
    case (Direction::Right):
        info += CPU_STR(index - 1);
        info += "    " + CPU_STR(m_player->m_grid->map[index - 1].data->height);
        info += '\n';
        info += CPU_STR(m_player->m_grid->CanCross(index, index - 1));
        break;
    }

    cpuDevice.DrawText(&m_font, info.c_str(), 0, 0);

}

void App::MyPixelShader(cpu_ps_io& io)
{
    // YOUR CODE HERE
    io.color = io.p.color;
}
