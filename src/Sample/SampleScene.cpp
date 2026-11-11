#include "SampleScene.h"

#include "../LightEngine/InputManager.h"
#include "../LightEngine/Debug.h"

#include "KeyBinding.h"

#include <SDL3/SDL_keycode.h>
#include <algorithm>
#include <cstdlib>
#include <ctime>

namespace
{
    const char* stateName(GridAgent::State _state)
    {
        switch (_state)
        {
        case GridAgent::State::Idle:
            return "Immobile";
        case GridAgent::State::Moving:
            return "En deplacement";
        case GridAgent::State::Waiting:
            return "En attente";
        }
        return "";
    }

    Color agentColor(int _id)
    {
        const Color colors[] = { Color::Blue, Color::Magenta, Color::Green, Color::Orange, Color::Cyan };
        return colors[_id % 5];
    }
}

int SampleScene::getGridIndex(const Vector2f& _pos) const
{
    int col = (int)(_pos.x / m_cellWidth);
    int row = (int)(_pos.y / m_cellHeight);

    if (_pos.x < 0.f || _pos.y < 0.f || col >= m_grid.size || row >= m_grid.size)
        return -1;
    return col + row * m_grid.size;
}

Vector2f SampleScene::cellCenter(int _index) const
{
    int col = _index % m_grid.size;
    int row = _index / m_grid.size;
    return { col * m_cellWidth + m_cellWidth / 2.f, row * m_cellHeight + m_cellHeight / 2.f };
}

void SampleScene::notify(const std::string& _message)
{
    m_message = _message;
    m_messageTimer = m_tuning.messageDuration;
}

void SampleScene::setUpActionMap()
{
    using namespace ee::input;

    m_actionMap.bind(Control::Spawn, { { SDLK_A, TriggerState::Held }, { MouseButton::Left, TriggerState::Released } });
    m_actionMap.bind(Control::Click, { { MouseButton::Left, TriggerState::Released } });
    m_actionMap.bind(Control::Waypoint, { { SDLK_LCTRL, TriggerState::Held }, { MouseButton::Left, TriggerState::Released } });
    m_actionMap.bind(Control::Waypoint, { { SDLK_RCTRL, TriggerState::Held }, { MouseButton::Left, TriggerState::Released } });
    m_actionMap.bind(Control::ToggleObstacle, { { MouseButton::Right, TriggerState::Released } });
    m_actionMap.bind(Control::AddHeight, { { SDLK_P, TriggerState::Released } });
    m_actionMap.bind(Control::AddHeight, { { SDLK_KP_PLUS, TriggerState::Released } });
    m_actionMap.bind(Control::RemoveHeight, { { SDLK_M, TriggerState::Released } });
    m_actionMap.bind(Control::RemoveHeight, { { SDLK_KP_MINUS, TriggerState::Released } });
    m_actionMap.bind(Control::TogglePatrol, { { SDLK_T, TriggerState::Released } });
    m_actionMap.bind(Control::Deselect, { { SDLK_ESCAPE, TriggerState::Released } });
    m_actionMap.bind(Control::DebugConnections, { { SDLK_1, TriggerState::Released } });
    m_actionMap.bind(Control::DebugPath, { { SDLK_2, TriggerState::Released } });
    m_actionMap.bind(Control::DebugOccupied, { { SDLK_3, TriggerState::Released } });
    m_actionMap.bind(Control::DebugSearch, { { SDLK_4, TriggerState::Released } });
    m_actionMap.bind(Control::ToggleHeight, { { SDLK_H, TriggerState::Released } });
    m_actionMap.bind(Control::Regenerate, { { SDLK_R, TriggerState::Released } });
}

void SampleScene::OnInitialize()
{
    m_cellWidth = (float)GetWindowWidth() / m_grid.size;
    m_cellHeight = (float)GetWindowHeight() / m_grid.size;

    srand((unsigned)time(nullptr));
    regenerate();
    setUpActionMap();
}

void SampleScene::regenerate()
{
    Grid<Cell> fresh(m_grid.size);

    for (int i = 0; i < m_grid.size * m_grid.size; i++)
    {
        if (m_agents.agentAt(i) != -1)
            continue;

        Cell* cell = m_grid.map[i].data;
        int col = i % m_grid.size;
        int row = i / m_grid.size;
        bool border = col == 0 || row == 0 || col == m_grid.size - 1 || row == m_grid.size - 1;

        cell->height = border ? 0.f : fresh.map[i].data->height;
        if (rand() % 100 < m_tuning.bumpChance)
            cell->height += 1.f;
        cell->isWalkable = border || rand() % 100 >= m_tuning.obstacleChance;
    }

    for (Node<Cell>& node : fresh.map)
        delete node.data;

    m_agents.setMaxHeight(m_tuning.maxStepHeight);
}

void SampleScene::handleInput(const Vector2f& _mousePos)
{
    int hovered = getGridIndex(_mousePos);

    if (m_actionMap.isActive(Control::DebugConnections))
        m_debug[(int)DebugView::Connections] = !m_debug[(int)DebugView::Connections];
    if (m_actionMap.isActive(Control::DebugPath))
        m_debug[(int)DebugView::Path] = !m_debug[(int)DebugView::Path];
    if (m_actionMap.isActive(Control::DebugOccupied))
        m_debug[(int)DebugView::Occupied] = !m_debug[(int)DebugView::Occupied];
    if (m_actionMap.isActive(Control::DebugSearch))
        m_debug[(int)DebugView::Search] = !m_debug[(int)DebugView::Search];
    if (m_actionMap.isActive(Control::ToggleHeight))
        m_showHeight = !m_showHeight;
    if (m_actionMap.isActive(Control::Deselect))
        m_selected = -1;
    if (m_actionMap.isActive(Control::Regenerate))
        regenerate();

    if (m_selected != -1 && m_actionMap.isActive(Control::TogglePatrol))
    {
        bool patrol = !m_agents.agent(m_selected).patrol;
        m_agents.setPatrol(m_selected, patrol);
        notify(patrol ? "Patrouille activee" : "Patrouille desactivee");
    }

    if (hovered == -1)
        return;

    if (m_actionMap.isActive(Control::Spawn))
    {
        int id = m_agents.spawn(hovered);
        if (id == -1)
            notify("Case non libre");
        else
            m_selected = id;
    }
    else if (m_actionMap.isActive(Control::Waypoint))
    {
        if (m_selected == -1)
            notify("Selectionne un agent d'abord");
        else if (m_agents.addWaypoint(m_selected, hovered) == false)
            notify("Point de passage refuse");
    }
    else if (m_actionMap.isActive(Control::Click))
    {
        int clicked = m_agents.agentAt(hovered);
        if (clicked != -1)
            m_selected = clicked;
        else if (m_selected != -1 && m_agents.setDestination(m_selected, hovered) == false)
            notify("Destination inaccessible ou occupee");
    }

    if (m_actionMap.isActive(Control::ToggleObstacle))
    {
        bool blocked = m_grid.map[hovered].data->isWalkable;
        if (m_agents.setObstacle(hovered, blocked) == false)
            notify("Un agent occupe cette case");
    }

    float height = m_grid.map[hovered].data->height;
    if (m_actionMap.isActive(Control::AddHeight))
        m_agents.setHeight(hovered, height + 1.f);
    if (m_actionMap.isActive(Control::RemoveHeight))
        m_agents.setHeight(hovered, height - 1.f);
}

void SampleScene::drawCells()
{
    for (int i = 0; i < m_grid.size * m_grid.size; i++)
    {
        const Cell* cell = m_grid.map[i].data;
        Color color{ 150, 40, 40 };

        if (cell->isWalkable)
        {
            int shade = std::clamp(60 + (int)(cell->height * 35.f), 15, 230);
            color = Color{ (uint8)shade, (uint8)shade, (uint8)shade };
        }

        Debug::DrawRectangle(cellCenter(i), { m_cellWidth - 1.f, m_cellHeight - 1.f }, color, true);
    }
}

void SampleScene::drawConnections()
{
    for (int i = 0; i < m_grid.size * m_grid.size; i++)
    {
        Vector2f start = cellCenter(i);
        for (const Node<Cell>* neighbor : m_grid.map[i].neighbors)
        {
            Vector2f end = cellCenter(neighbor->data->col + neighbor->data->row * m_grid.size);
            Debug::DrawLine(start, start + (end - start) / 3.f, Color::Green);
        }
    }
}

void SampleScene::drawOccupied()
{
    for (int i = 0; i < m_grid.size * m_grid.size; i++)
    {
        if (m_agents.agentAt(i) != -1)
            Debug::DrawRectangle(cellCenter(i), { m_cellWidth - 2.f, m_cellHeight - 2.f }, Color::Orange, false);
    }
}

void SampleScene::drawSearch()
{
    if (m_selected == -1)
        return;

    const GridAgent& agent = m_agents.agent(m_selected);
    Vector2f size{ m_cellWidth * 0.5f, m_cellHeight * 0.5f };

    for (int i : agent.explored)
        Debug::DrawRectangle(cellCenter(i), size, Color{ 60, 90, 200 }, true);
    for (int i : agent.frontier)
        Debug::DrawRectangle(cellCenter(i), size, Color::Cyan, true);
}

void SampleScene::drawPath()
{
    if (m_selected == -1)
        return;

    const GridAgent& agent = m_agents.agent(m_selected);

    if (agent.next != -1)
        Debug::DrawCircle(cellCenter(agent.next), m_cellWidth * 0.15f, Color::Green, true);
    for (int i : agent.path)
        Debug::DrawCircle(cellCenter(i), m_cellWidth * 0.15f, Color::Green, true);
    if (agent.state != GridAgent::State::Idle)
        Debug::DrawRectangle(cellCenter(agent.destination), { m_cellWidth * 0.8f, m_cellHeight * 0.8f }, Color::Green, false);

    float col, row;
    agent.position(m_grid.size, col, row);
    Vector2f pos{ col * m_cellWidth + m_cellWidth / 2.f, row * m_cellHeight - 4.f };
    Debug::DrawText(pos, stateName(agent.state), Color::White, 0.5f, 1.f);
}

void SampleScene::drawRoute()
{
    if (m_selected == -1)
        return;

    const GridAgent& agent = m_agents.agent(m_selected);
    if (agent.route.size() < 2)
        return;

    for (int i = 0; i < (int)agent.route.size(); i++)
    {
        int cell = agent.route[i];
        Color color = i == agent.routeIndex ? Color::Yellow : Color{ 200, 170, 60 };
        Debug::DrawRectangle(cellCenter(cell), { m_cellWidth * 0.7f, m_cellHeight * 0.7f }, color, false);
        Debug::DrawText(cellCenter(cell), std::to_string(i), color, 0.5f, 0.5f);
    }
}

void SampleScene::drawAgents()
{
    for (const GridAgent& agent : m_agents.agents())
    {
        float col, row;
        agent.position(m_grid.size, col, row);
        Vector2f center{ col * m_cellWidth + m_cellWidth / 2.f, row * m_cellHeight + m_cellHeight / 2.f };

        Debug::DrawCircle(center, m_cellWidth * 0.4f, agentColor(agent.id), true);
        if (agent.id == m_selected)
            Debug::DrawCircle(center, m_cellWidth * 0.5f, Color::Yellow, false);
    }
}

void SampleScene::drawHeights()
{
    for (int i = 0; i < m_grid.size * m_grid.size; i++)
        Debug::DrawText(cellCenter(i), std::to_string((int)m_grid.map[i].data->height), Color::White, 0.5f, 0.5f);
}

void SampleScene::drawHud()
{
    auto flag = [&](DebugView _view) { return m_debug[(int)_view] ? "on" : "off"; };

    Debug::DrawText({ 5.f, 5.f }, "A+clic: agent | clic: selection/destination | Ctrl+clic: point de passage | clic droit: obstacle | P/M: hauteur | T: patrouille | R: regenerer", Color::White);
    Debug::DrawText({ 5.f, 25.f },
        std::string("1 connexions: ") + flag(DebugView::Connections) +
        " | 2 chemin/etat: " + flag(DebugView::Path) +
        " | 3 occupees: " + flag(DebugView::Occupied) +
        " | 4 exploration: " + flag(DebugView::Search),
        Color::White);

    if (m_selected != -1)
    {
        const GridAgent& agent = m_agents.agent(m_selected);
        Debug::DrawText({ 5.f, 45.f },
            "Agent " + std::to_string(agent.id) + " : " + stateName(agent.state) + (agent.patrol ? " (patrouille)" : ""),
            Color::Yellow);
    }

    if (m_messageTimer > 0.f)
        Debug::DrawText({ 5.f, 65.f }, m_message, Color::Red);
}

void SampleScene::OnUpdate()
{
    float dt = GetDeltaTime();

    handleInput(InputManager::Get()->GetMousePosition());
    m_agents.update(dt);
    m_messageTimer -= dt;

    drawCells();
    if (m_debug[(int)DebugView::Search])
        drawSearch();
    if (m_debug[(int)DebugView::Connections])
        drawConnections();
    if (m_debug[(int)DebugView::Occupied])
        drawOccupied();
    if (m_debug[(int)DebugView::Path])
        drawPath();
    drawRoute();
    drawAgents();
    if (m_showHeight)
        drawHeights();
    drawHud();
}
