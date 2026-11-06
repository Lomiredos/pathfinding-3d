#pragma once

#include <pf-grid/Agent.h>
#include "StateMachine.h"
#include "GCell.h"

struct cpu_entity;
struct cpu_mesh;

class Enemy
{
    int m_stateCount = 3;
    float m_speed = 1.f;

    cpu_mesh m_mesh;
    cpu_entity* m_entity;

    Agent<GCell>* m_agent;
    StateMachine<Agent<GCell>>* m_stateMachine;

public:

    void CreateEnemy();
    void GeneratePatrolPath();
    void Update();

    void Delete();
};

