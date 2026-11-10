#pragma once
#include <type_traits>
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

    StateMachine(const StateMachine&) = delete;
    StateMachine& operator=(const StateMachine&) = delete;

    void Update();
    void SetState(int state);
    int GetCurrentState() const { return mCurrentState; }

    template<typename U>
    U* CreateAction(int state);
};

#include "StateMachine.inl"
