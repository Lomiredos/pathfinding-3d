#pragma once

#include <string>

#include "../LightEngine/Scene.h"
#include "../LightEngine/Vector.h"
#include "../pf-grid/Grid.h"
#include "../pf-grid/AgentManager.h"
#include "ActionMap.h"

enum class DebugView
{
    Connections,
    Path,
    Occupied,
    Search,
    Count
};

enum class Control
{
    Spawn,
    Click,
    Waypoint,
    ToggleObstacle,
    AddHeight,
    RemoveHeight,
    TogglePatrol,
    Deselect,
    DebugConnections,
    DebugPath,
    DebugOccupied,
    DebugSearch,
    ToggleHeight,
    Regenerate,
    Count
};

class SampleScene : public Scene
{
    struct Tuning
    {
        int gridSize = 30;
        float maxStepHeight = 1.5f;
        float messageDuration = 2.f;
        int obstacleChance = 12;
        int bumpChance = 15;
    };

    Tuning m_tuning;

    Grid<Cell> m_grid{ m_tuning.gridSize };
    AgentManager<Cell> m_agents{ &m_grid };
    ee::input::ActionMap<Control> m_actionMap;

    float m_cellWidth = 0.f;
    float m_cellHeight = 0.f;

    int m_selected = -1;
    bool m_debug[(int)DebugView::Count] = {};
    bool m_showHeight = false;

    std::string m_message;
    float m_messageTimer = 0.f;

private:
    int getGridIndex(const Vector2f& _pos) const;
    Vector2f cellCenter(int _index) const;
    void notify(const std::string& _message);

    void regenerate();
    void setUpActionMap();
    void handleInput(const Vector2f& _mousePos);

    void drawCells();
    void drawConnections();
    void drawOccupied();
    void drawSearch();
    void drawPath();
    void drawRoute();
    void drawAgents();
    void drawHeights();
    void drawHud();

public:
    void OnInitialize() override;
    void OnUpdate() override;
};
