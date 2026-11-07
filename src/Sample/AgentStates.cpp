#include "AgentStates.h"
#include "../LightEngine/Vector.h"

void PatrolState::OnStart(Agent<Cell>* pOwner)
{
    pOwner->SetPatrol(true);

}

void PatrolState::OnUpdate(Agent<Cell>* pOwner)
{
    if (pOwner->GetPathList().empty()) {

        pOwner->InvertStepList();
        //pOwner->RecalculPath(pOwner->GetStepList().front(), pOwner->GetStepList().back());
    }
    pOwner->PopFront();
}
void PatrolState::OnEnd(Agent<Cell>* pOwner)
{
}

bool PatrolCondition::OnTest(Agent<Cell>* owner)
{
    if (owner->m_patrol == false)
        return true;

    return false;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

void DirectState::OnStart(Agent<Cell>* pOwner)
{

}

void DirectState::OnUpdate(Agent<Cell>* pOwner)
{

}
void DirectState::OnEnd(Agent<Cell>* pOwner)
{
}

bool DirectCondition::OnTest(Agent<Cell>* owner)
{
    return false;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

void AttackState::OnStart(Agent<Cell>* pOwner)
{

}

void AttackState::OnUpdate(Agent<Cell>* pOwner)
{

}
void AttackState::OnEnd(Agent<Cell>* pOwner)
{
}

bool AttackCondition::OnTest(Agent<Cell>* owner)
{
    return false;
}
