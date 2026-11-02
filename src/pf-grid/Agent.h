#pragma once
#include <deque>
#include <vector>
#include <Cell.h>

#include "../pf-core/Utils.h"
#include "../pf-core/Node.h"


class Agent
{
private:


    //State machine à implémenter une fois SMTout clean, je crois  :D
    enum class AgentState {
        Patrol,
        Direct,
        Attack
    };

    //index 0 => end
    std::deque<Node<Cell>*> m_stepList;
    std::deque<Node<Cell>*> m_pathList;

    int m_priorityIndex = -1;

    bool patrol;
public:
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

                m_pathList.push_front(end);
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

            if (end->from != nullptr) {

                if (m_stepList.size() >= 1)
                    m_pathList.clear();
                while (end->from != nullptr) {

                    m_pathList.push_front(end);
                    end = end->from;
                }
            }
            start = _step;
        }

        Node<Cell>* end = pf::GetPathV2(start, endCell, _cost);

        while (end->from != nullptr) {

            m_pathList.push_front(end);
            end = end->from;
        }

    }

    void ClearPath() { m_pathList.clear(); m_stepList.clear(); }

    Node<Cell>* GetNext();
    Node<Cell>* MoveToNext();

    std::deque<Node<Cell>*> GetPathList() { return m_pathList; }
};

