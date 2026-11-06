#include "pch.h"
#include "Enemy.h"
#include "AgentStates.h"

#include "../LightEngine/Vector.h"


void Enemy::CreateEnemy()
{
    m_mesh = new cpu_mesh;
    m_mesh->CreateSphere(0.5f,10, 10);

    m_agent = new Agent<GCell>;


    m_entity = cpuEngine.CreateEntity();
    //m_entity->pMaterial = ;
    m_entity->transform.pos.y = 0.5f;
    m_entity->pMesh = m_mesh;

    m_stateMachine = new StateMachine<Agent<GCell>>(m_agent, m_stateCount);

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
        int index = cell->col + cell->row * grid->size;

        if (grid->map[index].data->isWalkable);
        {
            grid->map.push_back(node);
            i++;
        }
    }




}

void Enemy::Update()
{
    Grid<GCell>* grid = App::GetInstance().GetGrid();

    m_stateMachine->Update();

    if (m_agent->GetPathList().empty() == false) {

        V2 vec = m_agent->GetPathList().front();
        Vector2f target{ vec.x * grid->size + grid->size * 0.5f, vec.y * grid->size + grid->size * 0.5f };
        float dist = Vector2f::DistanceSqr(m_entity->transform.pos, target);
        if (dist < 0.1f) {
            m_agent->PopFront();
        }
        m_player->GoTo(target, 100.f);

    }

}

void Enemy::Delete()
{
    delete m_mesh;
    delete m_entity;
    delete m_agent;
}
