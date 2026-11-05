#include "pch.h"
#include "Enemy.h"
//#include "../cpu-engine/cpu_entity.h"



void Enemy::CreateEnemy()
{
    m_mesh = new cpu_mesh;
    m_mesh->CreateSphere(0.5f,10, 10);

    m_agent = new Agent;


    m_entity = cpuEngine.CreateEntity();
    //m_entity->pMaterial = ;
    m_entity->transform.pos.y = 0.5f;
    m_entity->pMesh = m_mesh;

    int i = 0;

    A* a = new A();

    m_stateMachine = new StateMachine<int>(5);

    //m_stateMachine = new StateMachine<int>(&i, m_stateCount);
}


void Enemy::GeneratePatrolPath()
{






}

void Enemy::Delete()
{
    delete m_mesh;
    delete m_entity;
    delete m_agent;
}
