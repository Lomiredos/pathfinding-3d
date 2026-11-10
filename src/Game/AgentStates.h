#pragma once
#include "StateMachine.h"
#include "Transition.h"
#include "Condition.h"

class Enemy;

class PlayerSpottedCondition : public Condition<Enemy>
{
public:
    bool OnTest(Enemy* owner) override;
};

class PlayerLostCondition : public Condition<Enemy>
{
public:
    bool OnTest(Enemy* owner) override;
};

class NoiseHeardCondition : public Condition<Enemy>
{
public:
    bool OnTest(Enemy* owner) override;
};

class SearchDoneCondition : public Condition<Enemy>
{
public:
    bool OnTest(Enemy* owner) override;
};

class PlayerInRangeCondition : public Condition<Enemy>
{
public:
    bool OnTest(Enemy* owner) override;
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

class PatrolState : public Action<Enemy>
{
protected:
    void OnStart(Enemy* pOwner) override;
    void OnUpdate(Enemy* pOwner) override;
    void OnEnd(Enemy* pOwner) override;
};

class DirectState : public Action<Enemy>
{
protected:
    void OnStart(Enemy* pOwner) override;
    void OnUpdate(Enemy* pOwner) override;
    void OnEnd(Enemy* pOwner) override;
};

class InvestigateState : public Action<Enemy>
{
protected:
    void OnStart(Enemy* pOwner) override;
    void OnUpdate(Enemy* pOwner) override;
    void OnEnd(Enemy* pOwner) override;
};

class AttackState : public Action<Enemy>
{
protected:
    void OnStart(Enemy* pOwner) override;
    void OnUpdate(Enemy* pOwner) override;
    void OnEnd(Enemy* pOwner) override;
};
