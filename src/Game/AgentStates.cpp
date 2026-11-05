#include "pch.h"
#include "AgentStates.h"
#include "../LightEngine/Vector.h"
#include "App.h"

void PatrolState::OnStart(Agent* pOwner)
{
    pOwner->SetPatrol(true);

}

void PatrolState::OnUpdate(Agent* pOwner)
{
    if (pOwner->GetPathList().empty()) {

        pOwner->InvertStepList();

        auto heightComp = [](const Node<GCell>* _a, const Node<GCell>* _b)
            {
                return std::fabs(_a->data->height - _b->data->height) * 10000 + ((_a->data->col != _b->data->col && _a->data->row != _b->data->row) ? sqrt(2) : 1.f);
            };
        pOwner->RecalculPath(pOwner->GetStepList().front(), pOwner->GetStepList().back(), heightComp, App::GetInstance().GetGrid(), App::GetInstance().GetGrid()->size, false);
    }
    pOwner->PopFront();
}
void PatrolState::OnEnd(Agent* pOwner)
{
}

bool PatrolCondition::OnTest(Agent* owner)
{
    if (owner->m_patrol == false)
        return true;

    return false;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

void DirectState::OnStart(Agent* pOwner)
{

}

void DirectState::OnUpdate(Agent* pOwner)
{

}
void DirectState::OnEnd(Agent* pOwner)
{
}

bool DirectCondition::OnTest(Agent* owner)
{
    return false;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

void AttackState::OnStart(Agent* pOwner)
{

}

void AttackState::OnUpdate(Agent* pOwner)
{

}
void AttackState::OnEnd(Agent* pOwner)
{
}

bool AttackCondition::OnTest(Agent* owner)
{
    return false;
}
