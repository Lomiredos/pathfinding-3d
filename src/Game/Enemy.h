#pragma once

#include <pf-grid/Agent.h>
#include "StateMachine.h"

struct cpu_entity;
struct cpu_mesh;

class Enemy
{
    int m_stateCount = 3;

    cpu_mesh* m_mesh;
    cpu_entity* m_entity;

    Agent* m_agent;
    StateMachine<Agent>* m_stateMachine;

public:

    void CreateEnemy();
    void GeneratePatrolPath();
    void Update();

    void Delete();
};

