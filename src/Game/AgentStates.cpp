#include "pch.h"
#include "AgentStates.h"
#include "../LightEngine/Vector.h"
#include "App.h"

void PatrolState::OnStart(Agent<GCell>* pOwner)
{
    pOwner->SetPatrol(true);

}

void PatrolState::OnUpdate(Agent<GCell>* pOwner)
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
void PatrolState::OnEnd(Agent<GCell>* pOwner)
{
}

bool PatrolCondition::OnTest(Agent<GCell>* owner)
{
    if (owner->m_patrol == false)
        return true;

    return false;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

void DirectState::OnStart(Agent<GCell>* pOwner)
{

}

void DirectState::OnUpdate(Agent<GCell>* pOwner)
{

}
void DirectState::OnEnd(Agent<GCell>* pOwner)
{
}

bool DirectCondition::OnTest(Agent<GCell>* owner)
{
    return false;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

void AttackState::OnStart(Agent<GCell>* pOwner)
{

}

void AttackState::OnUpdate(Agent<GCell>* pOwner)
{

}
void AttackState::OnEnd(Agent<GCell>* pOwner)
{
}

bool AttackCondition::OnTest(Agent<GCell>* owner)
{
    return false;
}
