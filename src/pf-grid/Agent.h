#pragma once
#include <deque>
#include <vector>
#include <Cell.h>

#include "../pf-core/Utils.h"
#include "../pf-core/Node.h"


class Agent
{
private:

    std::deque<Node<Cell>*> m_pathList;
    std::vector<Agent*> m_priorityList;

    int m_priorityIndex = -1;

    //index 0 => end
    std::deque<Node<Cell>*> m_stepList;

    bool patrol;
public:

    //Ajoute la liste de cell dans pathList
    template<typename CostFn>
    void StorePath(Node<Cell>* _start, Node<Cell>* _end, CostFn _cost, int _mapSize)
    {
        Node<Cell>* end = pf::GetPathV2(_start, _end, _cost);

        if (m_stepList.size() == 0)
            m_stepList.push_front(end);

        if (end->from != nullptr) {

            if(m_stepList.size() <= 1)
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
        m_stepList.push_back(_step);

        m_pathList.clear();

        for (int i = 1; i < m_stepList.size(); i++)
        {
            StorePath(start, m_stepList[i], _cost, _mapSize);
            start = _step;
        }
        StorePath(start, m_stepList[0], _cost, _mapSize);

    }

    Node<Cell>* MoveToNext();

    //Qui dans ma liste
    bool IsInList(Agent* _who);
};

