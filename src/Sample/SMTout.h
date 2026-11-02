#pragma once

#include <vector>

template<typename T>
class Transition;

template<typename T>
class Action
{
    std::vector<Transition<T>*> mTransitions;

private:
    int Update(T* pOwner);

public:
    ~Action();

    Transition<T>* CreateTransition(int state);

protected:
    virtual void OnStart(T* pOwner) = 0;
    virtual void OnUpdate(T* pOwner) = 0;
    virtual void OnEnd(T* pOwner) = 0;

    template<typename T>
    friend class StateMachine;
};

#include "Action.inl"
#pragma once

#include "Action.h"

#include "Transition.h"

template<typename T>
Action<T>::~Action()
{
    for (auto it : mTransitions)
    {
        delete it;
    }
}

template<typename T>
Transition<T>* Action<T>::CreateTransition(int state)
{
    Transition<T>* pTransition = new Transition<T>(state);
    mTransitions.push_back(pTransition);

    return pTransition;
}

template<typename T>
int Action<T>::Update(T* pOwner)
{
    OnUpdate(pOwner);

    for (const auto& t : mTransitions)
    {
        if (t->Try(pOwner))
        {
            return t->GetTransitionState();
        }
    }

    return -1;
}

#pragma once

template <typename T>
class Transition;

template<typename T>
class Condition
{
    bool Test(T* owner);

public:
    bool expected = true;

    virtual bool OnTest(T* owner) = 0;

    friend Transition<T>;
};

#include "Condition.inl"
#pragma once

#include "Condition.h"

template<typename T>
bool Condition<T>::Test(T* owner)
{
    return expected == OnTest(owner);
}#pragma once

#include <vector>

#include "Action.h"

template<typename T>
class StateMachine
{
    std::vector<Action<T>*> mActions;
    int mCurrentState;

    T* mOwner;

public:
    StateMachine(T* owner, int stateCount);
    ~StateMachine();

    void Update();
    void SetState(int state);
    int GetCurrentState() const { return mCurrentState; }

    template<typename U>
    U* CreateAction(int state);
};

#include "StateMachine.inl"
#include "StateMachine.h"

#include "Action.h"

template<typename T>
StateMachine<T>::StateMachine(T* owner, int stateCount)
{
    mOwner = owner;
    mCurrentState = -1;
    mActions.resize(stateCount);
}

template<typename T>
StateMachine<T>::~StateMachine()
{
    for (Action<T>* pAction : mActions)
        delete pAction;
}

template<typename T>
void StateMachine<T>::SetState(int state)
{
    if (mCurrentState > 0 && mCurrentState < mActions.size())
        mActions[mCurrentState]->OnEnd(mOwner);

    mCurrentState = state;

    mActions[mCurrentState]->OnStart(mOwner);
}

template<typename T>
void StateMachine<T>::Update()
{
    if (mCurrentState == -1)
        return;

    int transitionState = mActions[mCurrentState]->Update(mOwner);

    if (transitionState == -1)
        return;

    SetState(transitionState);
}

template<typename T>
template<typename U>
U* StateMachine<T>::CreateAction(int state)
{
    _ASSERT(state >= 0 && state < mActions.size());
    _ASSERT(mActions[state] == nullptr);

    static_assert(std::is_base_of<Action<T>, U>::value, "U must derive from Action<T>");

    U* pAction = new U();

    mActions[state] = pAction;

    return pAction;
}
#pragma once

#include <vector>

template<typename T>
class Condition;

template<typename T>
class Transition
{
protected:
    std::vector<Condition<T>*> mConditions;
    int mTransitionState;

public:
    Transition(int transitionState) : mTransitionState(transitionState) {}

    template<typename U>
    U* AddCondition(bool expected = true);

    bool Try(T* owner);
    int GetTransitionState() { return mTransitionState; }
};

#include "Transition.inl"
#pragma once

#include "Transition.h"

#include "Condition.h"

template<typename T>
template<typename U>
U* Transition<T>::AddCondition(bool expected)
{
    static_assert(std::is_base_of<Condition<T>, U>::value, "T must be derived from Condition");

    U* pCondition = new U();

    pCondition->expected = expected;

    mConditions.push_back(pCondition);

    return pCondition;
}

template<typename T>
bool Transition<T>::Try(T* owner)
{
    for (const auto& c : mConditions)
    {
        if (c->Test(owner) == false)
            return false;
    }

    return true;
}
