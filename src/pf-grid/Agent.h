#pragma once
#include <deque>
#include <vector>
#include <Cell.h>

#include "pf-core/Utils.h"
#include "pf-core/Node.h"
#include "Grid.h"

struct V2 {
    int x, y;
};


class Agent
{
private:

    enum class AgentState {
        Patrol,
        Direct,
        Attack
    };

    std::deque<Node<Cell>*> m_stepList;
    std::deque<V2> m_pathList;

    int m_priorityIndex = -1;


    std::deque<V2> DepilePath(Node<Cell>* _endNode);


public:
    bool m_patrol = true;

    void InvertStepList();

    void PopFront();

    template<typename CostFn, typename C >
    void RecalculPath(Node<Cell>* _start, Node<Cell>* _end, CostFn _cost, Grid<C>* _grid, int _mapSize, bool _erase)
    {
        m_pathList.clear();
        if (_erase)
            m_stepList.clear();

        m_stepList.push_front(_end);

        for (size_t i = 0; i < m_stepList.size() - 1; i++)
        {
            _grid->ResetGrid();
            Node<Cell>* end = pf::GetPathV2(m_stepList[i + 1], m_stepList[i], _cost);

            std::deque<V2> depile = DepilePath(end);
            m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());
        }
        _grid->ResetGrid();
        Node<Cell>* end = pf::GetPathV2(_start, m_stepList.back(), _cost);

        std::deque<V2> depile = DepilePath(end);
        m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());
    }

    void ClearPath() { m_pathList.clear(); m_stepList.clear(); }
    void SetPatrol(bool patrol) { m_patrol = patrol; }

    std::deque<V2> GetPathList() { return m_pathList; }
    std::deque<Node<Cell>*> GetStepList() { return m_stepList; }
};

