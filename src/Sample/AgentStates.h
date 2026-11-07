#pragma once
#include "StateMachine.h"
#include "../pf-grid/Agent.h"


class PatrolCondition: public Condition<Agent<Cell>>
{
    bool OnTest(Agent<Cell>* owner) override;

};
class PatrolTransition: public Transition<Agent<Cell>>
{

};
class PatrolState: public Action<Agent<Cell>>
{
public:
    void OnStart(Agent<Cell>* pOwner) override;
    void OnUpdate(Agent<Cell>* pOwner) override;
    void OnEnd(Agent<Cell>* pOwner) override;
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

class DirectCondition: public Condition<Agent<Cell>>
{
    bool OnTest(Agent<Cell>* owner) override;

};
class DirectTransition: public Transition<Agent<Cell>>
{

};
class DirectState: public Action<Agent<Cell>>
{
    void OnStart(Agent<Cell>* pOwner) override;
    void OnUpdate(Agent<Cell>* pOwner) override;
    void OnEnd(Agent<Cell>* pOwner) override;
};


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

class AttackCondition: public Condition<Agent<Cell>>
{
    bool OnTest(Agent<Cell>* owner) override;

};
class AttackTransition: public Transition<Agent<Cell>>
{

};
class AttackState: public Action<Agent<Cell>>
{
    void OnStart(Agent<Cell>* pOwner) override;
    void OnUpdate(Agent<Cell>* pOwner) override;
    void OnEnd(Agent<Cell>* pOwner) override;
};
