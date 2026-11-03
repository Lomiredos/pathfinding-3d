#pragma once

#include <vector>
#include <deque>

#include "../LightEngine/Scene.h"
#include "../pf-grid/Grid.h"
#include "ActionMap.h"

class DummyEntity;

enum class DebugInfo
{
    Neighbors,
    Height,
    Count
};

enum class Action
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
    ee::input::ActionMap<Action> m_actionMap;
    DummyEntity* m_player;
    std::deque<Vector2f> m_positions;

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
    void CheckAllAction(const Vector2f& _mousePos);

    void GoTo(Node<Cell>* _node);
    void FinishTravel();

    void DrawTarget();

public:
    void OnInitialize() override;
    void OnUpdate() override;
};
