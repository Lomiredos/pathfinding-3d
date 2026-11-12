#pragma once
#include <deque>
#include <Cell.h>

#include "pf-core/Node.h"
#include "Grid.h"

struct V2 {
    int x, y;
};

template<typename C>
class Agent
{
private:

    enum class AgentState {
        Patrol,
        Direct,
        Attack
    };

    std::deque<Node<C>*> m_stepList;
    Node<C>* m_target = nullptr;


    std::deque<V2> m_pathList;

    int m_priorityIndex = -1;


    std::deque<V2> DepilePath(Node<C>* _endNode)
    {
        std::deque<V2> result;

        while (_endNode->from != nullptr)
        {
            V2 vect{ _endNode->data->col , _endNode->data->row };
            result.push_front(vect);

            _endNode = _endNode->from;
        }
        return result;
    }


public:
    bool m_patrol = true;

    void InvertStepList();

    void PopFront();

    template<typename CostFn>
    void RecalculPath(Node<C>* _start, Node<C>* _end, CostFn _cost, Grid<C>* _grid, int _mapSize, bool _erase, const bool _addStep = false);

    void ClearPath() { m_pathList.clear(); m_stepList.clear(); }
    void SetPatrol(bool patrol) { m_patrol = patrol; }
    void SetTarget(Node<C>* _target) { m_target = _target; }

    const std::deque<V2>& GetPathList() const { return m_pathList; }
    const std::deque<Node<C>*>& GetStepList() const { return m_stepList; }
    void AddStep(Node<C>* _step) { m_stepList.push_front(_step); }
};

#include "Agent.inl"
