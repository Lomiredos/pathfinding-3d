#pragma once
#include <deque>
#include <vector>
#include <Cell.h>

#include "../pf-core/Utils.h"
#include "../pf-core/Node.h"
#include "Grid.h"

struct V2 {
    int x, y;
};


class Agent
{
private:


    //State machine à implémenter une fois SMTout clean, je crois  :D
    enum class AgentState {
        Patrol,
        Direct,
        Attack
    };

    std::deque<Node<Cell>*> m_stepList;
    std::deque<V2> m_pathList;

    int m_priorityIndex = -1;

    std::deque<V2> DepilePath(Node<Cell>* _endNode)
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

    void PopFront()
    {
        V2 ele = m_pathList.front();
        m_pathList.pop_front();
        if (ele.x != m_stepList.front()->data->col)
            return;
        if (ele.y != m_stepList.front()->data->row)
            return;

        m_stepList.pop_front();
    }

    template<typename CostFn>
    void RecalculPath(Node<Cell>* _start, Node<Cell>* _end, CostFn _cost, Grid _grid, int _mapSize, bool _erase)
    {
        m_pathList.clear();
        if (_erase)
            m_stepList.clear();

        m_stepList.push_back(_end);

        _grid.ResetGrid();

        Node<Cell>* end = pf::GetPathV2(_start, m_stepList.back(), _cost);

        std::deque<V2> depile = DepilePath(end);
        m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());

        for (size_t i = 0; i < m_stepList.size() - 1; i++)
        {
            _grid.ResetGrid();
            Node<Cell>* end = pf::GetPathV2(m_stepList[i + 1], m_stepList[i], _cost);

            std::deque<V2> depile = DepilePath(end);
            m_pathList.insert(m_pathList.end(), depile.begin(), depile.end());
        }
    }


    template<typename CostFn>
    void StorePath(Node<Cell>* _start, Node<Cell>* _end, CostFn _cost, int _mapSize)
    {
        m_stepList.clear();

        Node<Cell>* end = pf::GetPathV2(_start, _end, _cost);

        m_stepList.push_front(end);

        if (end->from != nullptr) {

            if(m_stepList.size() >= 1)
                m_pathList.clear();
            while (end->from != nullptr) {

                //m_pathList.push_front(end);
                end = end->from;
            }
        }
    }
    template<typename CostFn>
    void AddStep(Node<Cell>* _start, Node<Cell>* _step, CostFn _cost, int _mapSize)
    {
        Node<Cell>* start = _start;
        Node<Cell>* endCell = m_pathList.back();

        m_stepList.push_back(_step);
        m_pathList.clear();

        for (int i = 1; i < m_stepList.size(); i++)
        {
            Node<Cell>* end = pf::GetPathV2(start, m_stepList[i], _cost);
            start = m_stepList[i];

            //if (m_stepList.size() >= 1)
            //    m_pathList.clear();
            while (end->from != nullptr) {

                m_pathList.push_front(end);
                end = end->from;
            }
        }

        //Node<Cell>* finalPath = pf::GetPathV2(start, endCell, _cost);

        //while (finalPath->from != nullptr) {

        //    m_pathList.push_front(finalPath);
        //    finalPath = finalPath->from;
        //}

    }

    void ClearPath() { m_pathList.clear(); m_stepList.clear(); }

    //Node<Cell>* GetNext();
    //Node<Cell>* MoveToNext();

    std::deque<V2> GetPathList() { return m_pathList; }
};

