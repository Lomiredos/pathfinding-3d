#include "AgentStates.h"
#include "../LightEngine/Vector.h"

void PatrolState::OnStart(Agent* pOwner)
{
    pOwner->SetPatrol(true);

}

void PatrolState::OnUpdate(Agent* pOwner)
{
    if (pOwner->GetPathList().empty()) {

        pOwner->InvertStepList();

       
    }

}

void PatrolState::OnEnd(Agent* pOwner)
{
}

bool PatrolCondition::OnTest(Agent* owner)
{
    return false;
}
