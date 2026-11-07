#include "SampleScene.h"

#include "../pf-core/Utils.h"
#include "../LightEngine/InputManager.h"
#include "../LightEngine/Debug.h"

#include "DummyEntity.h"
#include "KeyBinding.h"

#include <SDL3/SDL_keycode.h>
#include <cmath>

#include "AgentStates.h"



void SampleScene::fillWall() {
    for (size_t i = 0; i < m_grid.size; i++) {
        for (size_t j = 0; j < m_grid.size; j++) {
            const Cell* cell = m_grid.map[j + i * m_grid.size].data;
            if (cell->isWalkable == false) {
                Vector2f center = Vector2f(j * m_cellWidth + m_cellWidth / 2, i * m_cellHeight + m_cellHeight / 2);
                Debug::DrawRectangle(center, {m_cellWidth, m_cellHeight}, Color::Red, true);
            }
            Vector2f center = Vector2f(j * m_cellWidth + m_cellWidth / 2, i * m_cellHeight + m_cellHeight / 2);
            Debug::DrawRectangle(center, {m_cellWidth, m_cellHeight}, Color::Red, true);
            
        }
    }

}
void SampleScene::drawNeighbors() {
    for (size_t i = 0; i < m_grid.size; i++) {
        for (size_t j = 0; j < m_grid.size; j++) {
            const Node<Cell> node = m_grid.map[j + i * m_grid.size];
            
            for (const Node<Cell>* neightbor : node.neighbors) {


                Vector2f startPos = { node.data->col * m_cellWidth + m_cellWidth / 2, node.data->row * m_cellHeight + m_cellHeight / 2};
                Vector2f nPos = { neightbor->data->col * m_cellWidth + m_cellWidth / 2, neightbor->data->row * m_cellHeight + m_cellHeight / 2};
                Vector2f trans = nPos - startPos;
                Vector2f midPos = startPos + trans / 3;

                Debug::DrawLine(startPos, midPos, Color::Green);
            }
        }
    }
}

void SampleScene::drawHeight()
{

    for (size_t i = 0; i < m_grid.size; i++)
    {
        for (size_t j = 0; j < m_grid.size; j++)
        {
            const Node<Cell> node = m_grid.map[j + i * m_grid.size];
           
            Vector2f startPos = {node.data->col * m_cellWidth + m_cellWidth / 2 - 3, node.data->row * m_cellHeight};

            Debug::DrawText(startPos, std::to_string((int)node.data->height), Color::White);
        }
    }
}

void SampleScene::DrawTarget()
{
    if (m_selectedNode == nullptr)
        return;

    Vector2f center{m_selectedNode->data->col * m_cellWidth + m_cellWidth * 0.5f, m_selectedNode->data->row * m_cellHeight + m_cellHeight * 0.5f};
    Debug::DrawRectangle(center, {m_cellHeight * 0.9f, m_cellHeight * 0.9f}, Color::Yellow, false);
}

void SampleScene::SetUpActionMap()
{
    m_actionMap.bind(Control::SelectCase, {{ee::input::MouseButton::Right, ee::input::TriggerState::Released}});
    m_actionMap.bind(Control::GoAtCase, {{ee::input::MouseButton::Left, ee::input::TriggerState::Released}});
    m_actionMap.bind(Control::FinishTravel, {{SDLK_SPACE, ee::input::TriggerState::Released}});
    m_actionMap.bind(Control::ToggleDebugMode, {{SDLK_V, ee::input::TriggerState::Released}});
    m_actionMap.bind(Control::ChangeDebugInfo, {{SDLK_C, ee::input::TriggerState::Released}});
    //m_actionMap.bind(Control::StartSwitchWall, {{SDLK_W, ee::input::TriggerState::Down}});
    //m_actionMap.bind(Control::SwitchWall, {{SDLK_W, ee::input::TriggerState::Held}});
    m_actionMap.bind(Control::AddHeight, {{SDLK_P, ee::input::TriggerState::Released}});
    m_actionMap.bind(Control::RemoveHeight, {{SDLK_M, ee::input::TriggerState::Released}});
    m_actionMap.bind(Control::AddHeight, {{SDLK_KP_PLUS, ee::input::TriggerState::Released}});     // pave num
    m_actionMap.bind(Control::RemoveHeight, {{SDLK_KP_MINUS, ee::input::TriggerState::Released}}); // same
}

void SampleScene::SetUpStateMachine()
{
    


}
      
int SampleScene::getGridIndex(const Vector2f& _Pos)
{

    int indexX = _Pos.x / m_cellWidth;
    int indexY = _Pos.y / m_cellHeight;


    return indexX + indexY * m_grid.size;
}

void SampleScene::OnInitialize()
{

    int WindowHeight = GetWindowHeight();
    int WindowWidth = GetWindowWidth();

    //m_grid.SetDiags(false);
    m_cellHeight = (float)WindowHeight / m_grid.size;
    m_cellWidth = (float)WindowWidth / m_grid.size;

    m_player = CreateEntity<DummyEntity>(m_cellHeight / 2, Color::Blue);
    m_player->SetPosition({m_cellWidth * 2, m_cellHeight * 2});

    PatrolState* patrolState = new PatrolState();
    DirectState* directState = new DirectState();
    AttackState* attackState = new AttackState();

    patrolState->CreateTransition(1)->AddCondition<PatrolCondition>();
    directState->CreateTransition(2)->AddCondition<DirectCondition>();
    directState->CreateTransition(0)->AddCondition<DirectCondition>();
    attackState->CreateTransition(0)->AddCondition<AttackCondition>();

    SetUpActionMap();
}

void SampleScene::CheckAllAction(const Vector2f& _mousePos)
{
    if (m_actionMap.isActive(Control::SelectCase))
    {
        Node<Cell>* newNode = &m_grid.map[getGridIndex(_mousePos)];
        if (m_selectedNode == newNode)
            m_selectedNode = nullptr;
        else
            m_selectedNode = newNode;
    }

    if (m_actionMap.isActive(Control::GoAtCase))
    {
        if (m_selectedNode == nullptr)
        {
            Node<Cell>& node = m_grid.map[getGridIndex(_mousePos)];
            GoTo(&node);
        }
        else
            GoTo(m_selectedNode);
    }

    //if (m_actionMap.isActive(Action::FinishTravel))
    //{
    //    if (m_positions.empty() == false)
    //        FinishTravel();
    //}

    if (m_actionMap.isActive(Control::ToggleDebugMode))
    {
        m_debugMode = !m_debugMode;
    }

    if (m_actionMap.isActive(Control::ChangeDebugInfo))
    {

        m_debuginfo = (DebugInfo)(((int)m_debuginfo + 1) % (int)(DebugInfo::Count)); // sexy nan ?
    }

    //if (m_actionMap.isActive(Control::StartSwitchWall))
    //{
    //    if (m_selectedNode)
    //        m_selectState = m_selectedNode->data->isWalkable;
    //    else
    //    {
    //        int index = getGridIndex(_mousePos);
    //        m_selectState = !m_grid.map[index].data->isWalkable;
    //    }
    //}

    //if (m_actionMap.isActive(Control::SwitchWall))
    //{
    //    if (m_selectedNode)
    //    {
    //        m_grid.Switch(m_selectedNode->data->col + m_selectedNode->data->row * m_grid.size, m_selectState);
    //    }
    //    else
    //    {
    //        int index = getGridIndex(_mousePos);
    //        m_grid.Switch(index, m_selectState);
    //    }
    //}

    if (m_actionMap.isActive(Control::AddHeight))
    {
        if (m_selectedNode)
        {
            m_selectedNode->data->height++;
            m_grid.addNeighBors(m_selectedNode->data->col + m_selectedNode->data->row * m_grid.size);
            for (auto n : m_grid.map[m_selectedNode->data->col + m_selectedNode->data->row * m_grid.size].neighbors) {
                m_grid.addNeighBors(n->data->col + n->data->row * m_grid.size);
            }
        }
    }

    if (m_actionMap.isActive(Control::RemoveHeight))
    {
        if (m_selectedNode)
        {
            m_selectedNode->data->height--;
            m_grid.addNeighBors(m_selectedNode->data->col + m_selectedNode->data->row * m_grid.size);
            for (auto n : m_grid.map[m_selectedNode->data->col + m_selectedNode->data->row * m_grid.size].neighbors) {
                m_grid.addNeighBors(n->data->col + n->data->row * m_grid.size);
            }
        }

    }
}

void SampleScene::GoTo(Node<Cell>* _node)
{
    //int playerPos = getGridIndex(m_player->GetPosition());

    //m_grid.ResetGrid();

    //auto heightComp = [](const Node<Cell>* _a, const Node<Cell>* _b)
    //{
    //    return std::fabs(_a->data->height - _b->data->height) * 10000 + ((_a->data->col != _b->data->col && _a->data->row != _b->data->row) ? sqrt(2) : 1.f);
    //};

    //m_agent->RecalculPath(&m_grid.map[playerPos], _node, heightComp, &m_grid, m_grid.size, false);
}

//void SampleScene::FinishTravel()
//{
//    m_player
//    m_player->SetPosition(m_agent->GetPathList().back());
//    m_positions.clear();
//}

void SampleScene::OnUpdate()
{

    InputManager* input = InputManager::Get();
    //fillWall();
    Vector2f mousePos = input->GetMousePosition();

    CheckAllAction(mousePos);

    if (m_agent->GetPathList().empty() == false) {

        V2 vec = m_agent->GetPathList().front();
        Vector2f target{ vec.x * m_cellWidth + m_cellWidth * 0.5f, vec.y * m_cellHeight + m_cellHeight * 0.5f};
        float dist = Vector2f::DistanceSqr(m_player->GetPosition(), target);
        if (dist < 0.1f) {
            m_agent->PopFront();
        }
        m_player->GoTo(target, 100.f);

    }
    for (const V2& ele : m_agent->GetPathList())
    {
        Vector2f target{ ele.x * m_cellWidth + m_cellWidth * 0.5f, ele.y * m_cellHeight + m_cellHeight * 0.5f };
        Debug::DrawCircle(target, m_cellWidth * 0.4f, Color::Red, true);
    }

    if (m_debugMode) {

        if (m_debuginfo == DebugInfo::Neighbors)
            drawNeighbors();
        else if (m_debuginfo == DebugInfo::Height)
            drawHeight();
    }

    DrawTarget();
}
