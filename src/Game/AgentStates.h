#pragma once
#include "StateMachine.h"
#include "../pf-grid/Agent.h"
#include "GCell.h"


class PatrolCondition: public Condition<Agent<GCell>>
{
    bool OnTest(Agent<GCell>* owner) override;

};
class PatrolTransition: public Transition<Agent<GCell>>
{

};
class PatrolState: public Action<Agent<GCell>>
{
public:
    void OnStart(Agent<GCell>* pOwner) override;
    void OnUpdate(Agent<GCell>* pOwner) override;
    void OnEnd(Agent<GCell>* pOwner) override;
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

class DirectCondition: public Condition<Agent<GCell>>
{
    bool OnTest(Agent<GCell>* owner) override;

};
class DirectTransition: public Transition<Agent<GCell>>
{

};
class DirectState: public Action<Agent<GCell>>
{
    void OnStart(Agent<GCell>* pOwner) override;
    void OnUpdate(Agent<GCell>* pOwner) override;
    void OnEnd(Agent<GCell>* pOwner) override;
};


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

class AttackCondition: public Condition<Agent<GCell>>
{
    bool OnTest(Agent<GCell>* owner) override;

};
class AttackTransition: public Transition<Agent<GCell>>
{

};
class AttackState: public Action<Agent<GCell>>
{
    void OnStart(Agent<GCell>* pOwner) override;
    void OnUpdate(Agent<GCell>* pOwner) override;
    void OnEnd(Agent<GCell>* pOwner) override;
};
