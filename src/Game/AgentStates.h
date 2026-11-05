#pragma once
#include "StateMachine.h"
#include "../pf-grid/Agent.h"


class PatrolCondition: public Condition<Agent>
{
    bool OnTest(Agent* owner) override;

};
class PatrolTransition: public Transition<Agent>
{

};
class PatrolState: public Action<Agent>
{
public:
    void OnStart(Agent* pOwner) override;
    void OnUpdate(Agent* pOwner) override;
    void OnEnd(Agent* pOwner) override;
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

class DirectCondition: public Condition<Agent>
{
    bool OnTest(Agent* owner) override;

};
class DirectTransition: public Transition<Agent>
{

};
class DirectState: public Action<Agent>
{
    void OnStart(Agent* pOwner) override;
    void OnUpdate(Agent* pOwner) override;
    void OnEnd(Agent* pOwner) override;
};


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

class AttackCondition: public Condition<Agent>
{
    bool OnTest(Agent* owner) override;

};
class AttackTransition: public Transition<Agent>
{

};
class AttackState: public Action<Agent>
{
    void OnStart(Agent* pOwner) override;
    void OnUpdate(Agent* pOwner) override;
    void OnEnd(Agent* pOwner) override;
};
