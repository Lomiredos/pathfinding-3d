#pragma once

#include <pf-grid/Agent.h>
#include "StateMachine.h"
#include "GCell.h"

struct cpu_entity;
struct cpu_mesh;

class Enemy
{
    int m_stateCount = 3;
    float m_speed = 3.5f;
    int m_spotDist = 4;

    float m_cellSize;

    cpu_mesh m_mesh;
    cpu_entity* m_entity;

    Agent<GCell>* m_agent;
    StateMachine<Agent<GCell>>* m_stateMachine;

public:

    void CreateEnemy(float cellSize);
    void GeneratePatrolPath();
    void Update();

    void Target(Node<GCell>* _target);
    void BackToPatrol();

    int GetSpotDist() { return m_spotDist; };
    void GetPath();
    cpu_entity* GetEntity() { return m_entity; }


    void Delete();
};

