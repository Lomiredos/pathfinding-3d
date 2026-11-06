#include "pch.h"
#include "Enemy.h"
#include "AgentStates.h"


void Enemy::CreateEnemy()
{
    m_mesh.CreateSphere(0.5f,5, 5, CPU_GREEN);

    m_entity = cpuEngine.CreateEntity();

    m_entity->transform.pos.x = 1.f;
    m_entity->transform.pos.y = 0.5f;
    m_entity->transform.pos.z = 1.f;
    m_entity->pMesh = &m_mesh;

    m_agent = new Agent<GCell>();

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
    srand(time(NULL));


    m_agent->AddStep(&grid->map[App::GetInstance().m_player->currentIndex()]);


    //for (int i = 0; i < 5;)
    //{
    //    float r = (rand() / (grid->size * grid->size)) + 1;

    //    if (grid->map[r].data->isWalkable);
    //    {
    //        m_agent->AddStep(&grid->map[r]);
    //        i++;
    //    }
    //}
}

void Enemy::Update()
{
    //return;

    Grid<GCell>* grid = App::GetInstance().GetGrid();
    float dt = cpuTime.GetInstance().delta;
    //m_stateMachine->Update();

    GeneratePatrolPath();

    if (m_agent->GetPathList().empty()) {
        //if(m_agent->m_patrol)
        //    m_agent->InvertStepList();

        auto heightComp = [](const Node<GCell>* _a, const Node<GCell>* _b)
        {
            return std::fabs(_a->data->height - _b->data->height) * 10000 + ((_a->data->col != _b->data->col && _a->data->row != _b->data->row) ? sqrt(2) : 1.f);
        };

        int col = (int)std::lround(m_entity->transform.pos.x / 1);
        int row = (int)std::lround(m_entity->transform.pos.z / 1);
  

        Node<GCell>* cell = &grid->map[col + row * grid->size];

        m_agent->RecalculPath(cell, m_agent->GetStepList().back(), heightComp, grid, grid->size, false);
    }
    //m_agent->PopFront();

    if (m_agent->GetPathList().empty() == false) {

        V2 vec = m_agent->GetPathList().front();
        V2 target{ vec.x * grid->size, vec.y * grid->size};
        V2 entityPos{ m_entity->transform.pos.x,m_entity->transform.pos.z };


        float dtX = entityPos.x - target.x;
        float dtY = entityPos.y - target.y;

        float carredist = dtX * dtX + dtY * dtY;

        if (carredist <= 0.2f) {
            m_agent->PopFront();
        }

        V2 transfo = {target.x - entityPos.x, target.y - entityPos.y};

        m_entity->transform.LookAt(target.x, 0.5f, target.y);
        m_entity->transform.Move(m_speed * dt);
    }
}

void Enemy::Delete()
{
    delete m_agent;
}
