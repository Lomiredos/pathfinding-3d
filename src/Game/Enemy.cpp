#include "pch.h"
#include "Enemy.h"
#include "AgentStates.h"



void Enemy::CreateEnemy()
{
    m_mesh = new cpu_mesh;
    m_mesh->CreateSphere(0.5f,10, 10);

    m_agent = new Agent;


    m_entity = cpuEngine.CreateEntity();
    //m_entity->pMaterial = ;
    m_entity->transform.pos.y = 0.5f;
    m_entity->pMesh = m_mesh;

    m_stateMachine = new StateMachine<Agent>(m_agent, m_stateCount);

    PatrolState* patrolState = new PatrolState();
    DirectState* directState = new DirectState();
    AttackState* attackState = new AttackState();

    patrolState->CreateTransition(1)->AddCondition<PatrolCondition>();
    directState->CreateTransition(2)->AddCondition<DirectCondition>();
    directState->CreateTransition(0)->AddCondition<DirectCondition>();
    attackState->CreateTransition(0)->AddCondition<AttackCondition>();
}


void Enemy::GeneratePatrolPath()
{
    Grid<GCell>* grid = App::GetInstance().GetGrid();
    fnl_state noise = fnlCreateState();
    noise.seed = time(NULL);
    noise.frequency = 0.25f;

    for (int i = 0; i < 5;)
    {
        Node<GCell> node;
        GCell* cell = new GCell(i / grid->size, i % grid->size, fnlGetNoise2D(&noise, i / grid->size, i % grid->size) < 0.5f ? 0 : 1);
        node.data = cell;
        if(cell->col == grid->map[0].data->isWalkable)

        map.push_back(node);
    }




}

void Enemy::Update()
{
}

void Enemy::Delete()
{
    delete m_mesh;
    delete m_entity;
    delete m_agent;
}
