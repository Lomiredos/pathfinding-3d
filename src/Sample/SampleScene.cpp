#include "SampleScene.h"

#include "../pf-core/Utils.h"
#include "../LightEngine/InputManager.h"
#include "../LightEngine/Debug.h"

#include "DummyEntity.h"
#include "KeyBinding.h"

#include <SDL3/SDL_keycode.h>
#include <cmath>

void SampleScene::fillWall() {
    for (size_t i = 0; i < m_grid.size; i++) {
        for (size_t j = 0; j < m_grid.size; j++) {
            const Cell* cell = m_grid.map[j + i * m_grid.size].data;
            if (cell->isWalkable == false) {
                Vector2f center = Vector2f(j * m_cellWidth + m_cellWidth / 2, i * m_cellHeight + m_cellHeight / 2);
                Debug::DrawRectangle(center, {m_cellWidth, m_cellHeight}, Color::Red, true);
            }
        }
    }

}
void SampleScene::drawNeighbors() {
    for (size_t i = 0; i < m_grid.size; i++) {
        for (size_t j = 0; j < m_grid.size; j++) {
            const Node<Cell> node = m_grid.map[j + i * m_grid.size];
            if (node.data->isWalkable == false) continue;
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
            if (node.data->isWalkable == false)
                continue;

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
    m_actionMap.bind(Action::SelectCase, {{ee::input::MouseButton::Right, ee::input::TriggerState::Released}});
    m_actionMap.bind(Action::GoAtCase, {{ee::input::MouseButton::Left, ee::input::TriggerState::Released}});
    m_actionMap.bind(Action::FinishTravel, {{SDLK_SPACE, ee::input::TriggerState::Released}});
    m_actionMap.bind(Action::ToggleDebugMode, {{SDLK_V, ee::input::TriggerState::Released}});
    m_actionMap.bind(Action::ChangeDebugInfo, {{SDLK_C, ee::input::TriggerState::Released}});
    m_actionMap.bind(Action::StartSwitchWall, {{SDLK_W, ee::input::TriggerState::Down}});
    m_actionMap.bind(Action::SwitchWall, {{SDLK_W, ee::input::TriggerState::Held}});
    m_actionMap.bind(Action::AddHeight, {{SDLK_P, ee::input::TriggerState::Released}});
    m_actionMap.bind(Action::RemoveHeight, {{SDLK_M, ee::input::TriggerState::Released}});
    m_actionMap.bind(Action::AddHeight, {{SDLK_KP_PLUS, ee::input::TriggerState::Released}});     // pave num
    m_actionMap.bind(Action::RemoveHeight, {{SDLK_KP_MINUS, ee::input::TriggerState::Released}}); // same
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

    m_cellHeight = (float)WindowHeight / m_grid.size;
    m_cellWidth = (float)WindowWidth / m_grid.size;

    m_player = CreateEntity<DummyEntity>(m_cellHeight / 2, Color::Blue);
    m_player->SetPosition({m_cellWidth * 2, m_cellHeight * 2});

    SetUpActionMap();
}

void SampleScene::CheckAllAction(const Vector2f& _mousePos)
{
    if (m_actionMap.isActive(Action::SelectCase))
    {
        Node<Cell>* newNode = &m_grid.map[getGridIndex(_mousePos)];
        if (m_selectedNode == newNode)
            m_selectedNode = nullptr;
        else
            m_selectedNode = newNode;
    }

    if (m_actionMap.isActive(Action::GoAtCase))
    {
        if (m_selectedNode == nullptr)
        {
            Node<Cell>& node = m_grid.map[getGridIndex(_mousePos)];
            GoTo(&node);
        }
        else
            GoTo(m_selectedNode);
    }

    if (m_actionMap.isActive(Action::FinishTravel))
    {
        if (m_positions.empty() == false)
            FinishTravel();
    }

    if (m_actionMap.isActive(Action::ToggleDebugMode))
    {
        m_debugMode = !m_debugMode;
    }

    if (m_actionMap.isActive(Action::ChangeDebugInfo))
    {

        m_debuginfo = (DebugInfo)(((int)m_debuginfo + 1) % (int)(DebugInfo::Count)); // sexy nan ?
    }

    if (m_actionMap.isActive(Action::StartSwitchWall))
    {
        if (m_selectedNode)
            m_selectState = m_selectedNode->data->isWalkable;
        else
        {
            int index = getGridIndex(_mousePos);
            m_selectState = !m_grid.map[index].data->isWalkable;
        }
    }

    if (m_actionMap.isActive(Action::SwitchWall))
    {
        if (m_selectedNode)
        {
            m_grid.Switch(m_selectedNode->data->col + m_selectedNode->data->row * m_grid.size, m_selectState);
        }
        else
        {
            int index = getGridIndex(_mousePos);
            m_grid.Switch(index, m_selectState);
        }
    }

    if (m_actionMap.isActive(Action::AddHeight))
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

    if (m_actionMap.isActive(Action::RemoveHeight))
    {
        if (m_selectedNode)
        {
            m_selectedNode->data->height--;
            m_selectedNode->data->height++;
            m_grid.addNeighBors(m_selectedNode->data->col + m_selectedNode->data->row * m_grid.size);
            for (auto n : m_grid.map[m_selectedNode->data->col + m_selectedNode->data->row * m_grid.size].neighbors) {
                m_grid.addNeighBors(n->data->col + n->data->row * m_grid.size);
            }
        }

    }
}

void SampleScene::GoTo(Node<Cell>* _node)
{

    int playerPos = getGridIndex(m_player->GetPosition());

    m_grid.ResetGrid();

    auto heightComp = [](const Node<Cell>* _a, const Node<Cell>* _b)
    {
        return std::fabs(_a->data->height - _b->data->height) * 10000 + ((_a->data->col != _b->data->col && _a->data->row != _b->data->row) ? sqrt(2) : 1.f);
    };

    Node<Cell>* end = pf::GetPathV2(&m_grid.map[playerPos], _node, heightComp);

    if (end->from != nullptr)
    {

        m_positions.clear();
        while (end->from != nullptr)
        {
            Vector2f pos;
            pos.x = end->data->col * m_cellWidth + m_cellWidth / 2;
            pos.y = end->data->row * m_cellHeight + m_cellHeight / 2;
            m_positions.push_front(pos);
            end = end->from;
        }
    }
}

void SampleScene::FinishTravel()
{

    m_player->SetPosition(m_positions.back());
    m_positions.clear();
}

void SampleScene::OnUpdate()
{

    InputManager* input = InputManager::Get();
    fillWall();
    Vector2f mousePos = input->GetMousePosition();

    CheckAllAction(mousePos);
    if (m_positions.empty() == false) {

        m_player->GoTo({ m_positions[0].x, m_positions[0].y}, 100.f);
        float dist = Vector2f::DistanceSqr(m_player->GetPosition(), { m_positions[0].x, m_positions[0].y });
        if (dist < 0.001f) {
            m_positions.pop_front();
        }

        for (Vector2f p : m_positions) {
            Debug::DrawCircle(p, m_cellWidth / 5, Color::Red, true);
        }
    }

    if (m_debugMode) {

        if (m_debuginfo == DebugInfo::Neighbors)
            drawNeighbors();
        else if (m_debuginfo == DebugInfo::Height)
            drawHeight();
    }

    DrawTarget();
}
