#pragma once

#include "Scene.h"
#include "../pf-grid/Grid.h"
#include "../pf-grid/Agent.h"
#include"../pf-grid/AgentManager.h"

#include <Vector>

#include <deque>

#include "../LightEngine/Scene.h"
#include "../pf-grid/Grid.h"
#include "ActionMap.h"
#include "StateMachine.h" 



class DummyEntity;

enum class DebugInfo
{
    Neighbors,
    Height,
    Count
};

enum class Control
{
    SelectCase,
    GoAtCase,
    FinishTravel,
    ToggleDebugMode,
    ChangeDebugInfo,
    StartSwitchWall,
    SwitchWall,
    AddHeight,
    RemoveHeight,
    Count
};

class SampleScene : public Scene
{
    Grid m_grid{30};
    ee::input::ActionMap<Control> m_actionMap;
    DummyEntity* m_player;

    //Non complet, à ne pas utiliser de suite
    AgentManager* m_agentManager = new AgentManager();

    Agent* m_agent = new Agent();
    StateMachine<Agent>* m_stateMachineA = new StateMachine<Agent>(m_agent, 3);

    float m_cellHeight;
    float m_cellWidth;

    Node<Cell>* m_selectedNode = nullptr;

    bool m_debugMode = false;
    DebugInfo m_debuginfo = DebugInfo::Neighbors;
    bool m_selectState = false;

private:
    int getGridIndex(const Vector2f& _mousePos);
    void fillWall();
    void drawNeighbors();
    void drawHeight();
    void SetUpActionMap();
    void SetUpStateMachine();
    void CheckAllAction(const Vector2f& _mousePos);

    void GoTo(Node<Cell>* _node);
    //void FinishTravel();

    void DrawTarget();

public:
    void OnInitialize() override;
    void OnUpdate() override;


    //friend class PatrolState;
    //friend class DirectState;
    //friend class AttackState;
    //friend class PatrolTransition;
    //friend class DirectTransition;
    //friend class AttackTransition;
    //friend class PatrolCondition;
    //friend class DirectCondition;
    //friend class AttackCondition;
};
