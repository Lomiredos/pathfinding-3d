#include "pch.h"
#include "Enemy.h"
#include "AgentStates.h"


void Enemy::CreateEnemy(float cellSize)
{
    m_cellSize = cellSize;
    m_mesh.CreateSphere(0.5f,5, 5, CPU_GREEN);

    m_entity = cpuEngine.CreateEntity();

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

    GeneratePatrolPath();

    m_entity->transform.pos.x = m_agent->GetStepList().front()->data->col * m_cellSize;
    m_entity->transform.pos.y = 0.5f;
    m_entity->transform.pos.z = m_agent->GetStepList().front()->data->row * m_cellSize;
}


void Enemy::GeneratePatrolPath()
{
    Grid<GCell>* grid = App::GetInstance().GetGrid();

    for (int i = 0; i < 5;) {
        int r = rand() % (grid->size * grid->size) ;
        GCell* node = grid->map[r].data;

        if (node->col <= 0)
            continue;
        if (node->col >= grid->size)
            continue;
        if (node->row <= 0)
            continue;
        if (node->row >= grid->size)
            continue;

        if (node->height == 0) {
            for (int i = 0; i < m_agent->GetStepList().size(); i++) {
                if (m_agent->GetStepList()[i] == &grid->map[r])
                    break;
            }
            m_agent->AddStep(&grid->map[r]);
            i++;
        }
    }
}

void Enemy::Update()
{
    float dt = cpuTime.GetInstance().delta;

    GetPath();

    if (m_agent->GetPathList().empty() == false) {

        V2 V2cell = m_agent->GetPathList().front();
        V2 target = { V2cell.x * m_cellSize, V2cell.y * m_cellSize };
        V2 enemyPos = { m_entity->transform.pos.x, m_entity->transform.pos.z };
        V2 direction = { target.x - enemyPos.x, target.y - enemyPos.y };

        float dist = std::sqrt((direction.x * direction.x) + (direction.y * direction.y));
        float step = m_speed * dt;

        if (dist <= step && dist <= 0.1f) {
            m_agent->PopFront();
            return;
        }

        direction.x = direction.x / dist;
        direction.y = direction.y / dist;

        m_entity->transform.pos.x += direction.x * step;
        m_entity->transform.pos.z += direction.y * step;
    }
}

void Enemy::Target(Node<GCell>* _target)
{
    Grid<GCell>* grid = App::GetInstance().GetGrid();

    auto heightComp = [](const Node<GCell>* _a, const Node<GCell>* _b)
        {
            return std::fabs(_a->data->height - _b->data->height) * 10000 + ((_a->data->col != _b->data->col && _a->data->row != _b->data->row) ? sqrt(2) : 1.f);
        };

    int col = m_entity->transform.pos.x / m_cellSize;
    int row = m_entity->transform.pos.z / m_cellSize;

    Node<GCell>* cell = &grid->map[col + row * grid->size];

    m_agent->RecalculPath(cell, _target, heightComp, grid, grid->size, true, true);
}

void Enemy::GetPath()
{
    Grid<GCell>* grid = App::GetInstance().GetGrid();

    if (m_agent->m_patrol) {
        if (m_agent->GetStepList().empty() == false) {
            if (m_agent->GetPathList().empty() == false) {

                //V2 stepCord = { m_agent->GetStepList().back()->data->col, m_agent->GetStepList().back()->data->row };
                //V2 pathCord = { m_agent->GetPathList().back().x, m_agent->GetPathList().back().y };

                //if (stepCord.x == pathCord.x && stepCord.y == pathCord.y)
                //    m_agent->InvertStepList();
            }
        }
    }

    if (m_agent->GetPathList().empty()) {


        auto heightComp = [](const Node<GCell>* _a, const Node<GCell>* _b)
            {
                return std::fabs(_a->data->height - _b->data->height) * 10000 + ((_a->data->col != _b->data->col && _a->data->row != _b->data->row) ? sqrt(2) : 1.f);
            };

        int col = m_entity->transform.pos.x / m_cellSize;
        int row = m_entity->transform.pos.z / m_cellSize;

        Node<GCell>* cell = &grid->map[col + row * grid->size];

        m_agent->RecalculPath(cell, m_agent->GetStepList().back(), heightComp, grid, grid->size, false);
    }
}

void Enemy::Delete()
{
    delete m_agent;
}
