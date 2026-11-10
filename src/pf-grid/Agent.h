#pragma once
#include <algorithm>
#include <deque>
#include <vector>
#include <Cell.h>

#include "pf-core/Utils.h"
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

    void InvertStepList()
    {
        std::reverse(m_stepList.begin(), m_stepList.end());
    }

    void PopFront()
    {
        if (m_pathList.empty())
            return;

        V2 ele = m_pathList.front();
        m_pathList.pop_front();

        if (m_patrol || m_target != nullptr || m_stepList.empty())
            return;

        if (ele.x != m_stepList.back()->data->col)
            return;
        if (ele.y != m_stepList.back()->data->row)
            return;

        m_stepList.pop_back();
    }

    template<typename CostFn>
    void RecalculPath(Node<C>* _start, Node<C>* _end, CostFn _cost, Grid<C>* _grid, int _mapSize, bool _erase, const bool _addStep = false)
    {
        m_pathList.clear();
        if (m_patrol == false && m_target != nullptr) {
            _grid->ResetGrid();
            Node<C>* end = pf::GetPathV2(_start, m_target, _cost);

            std::deque<V2> depile = DepilePath(end);
            m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());
            return;
        }

        if (_erase)
            m_stepList.clear();
        if(_addStep)
            m_stepList.push_front(_end);

        if (m_stepList.empty())
            return;

        for (size_t i = 0; i + 1 < m_stepList.size(); i++) {
            _grid->ResetGrid();
            Node<C>* end = pf::GetPathV2(m_stepList[i + 1], m_stepList[i], _cost);

            std::deque<V2> depile = DepilePath(end);
            m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());
        }
        _grid->ResetGrid();
        Node<C>* end = pf::GetPathV2(_start, m_stepList.back(), _cost);

        std::deque<V2> depile = DepilePath(end);
        m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());
    }

    void ClearPath() { m_pathList.clear(); m_stepList.clear(); }
    void SetPatrol(bool patrol) { m_patrol = patrol; }
    void SetTarget(Node<C>* _target) { m_target = _target; }

    const std::deque<V2>& GetPathList() const { return m_pathList; }
    const std::deque<Node<C>*>& GetStepList() const { return m_stepList; }
    void AddStep(Node<C>* _step) { m_stepList.push_front(_step); }
};

