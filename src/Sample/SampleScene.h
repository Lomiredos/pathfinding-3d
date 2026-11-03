#pragma once

#include "Scene.h"
#include "../pf-grid/Grid.h"
#include "../pf-grid/Agent.h"
#include"../pf-grid/AgentManager.h"

#include <Vector>
#include <Agent.h>

#include <deque>


class DummyEntity;

class SampleScene : public Scene
{

    Grid m_grid{ 30, 10000000 };
    DummyEntity* m_player;

    //Non complet, à ne pas utiliser de suite
    AgentManager* m_agentManager = new AgentManager();

    Agent* m_agent = new Agent();

    std::deque<Vector2f> m_positions;

    float m_cellHeight;
    float m_cellWidth;

    bool m_debugMode = false;

    bool m_selectState = false;

private:
    int getGridIndex(const Vector2f& _mousePos);
    void fillWall();
    void drawNeighbors();

public:
    void OnInitialize() override;
    void OnUpdate() override;
};
