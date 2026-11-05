#include "Agent.h"

std::deque<V2> Agent::DepilePath(Node<Cell>* _endNode)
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

void Agent::InvertStepList()
{
    std::deque<Node<Cell>*> result;

    for (int i = 0; i < m_stepList.size(); i++)
    {
        result.push_back(m_stepList.front());
    }
    m_stepList = result;
}

void Agent::PopFront()
{
    V2 ele = m_pathList.front();
    m_pathList.pop_front();
    if (ele.x != m_stepList.back()->data->col)
        return;
    if (ele.y != m_stepList.back()->data->row)
        return;

    if (m_patrol)
        return;
    m_stepList.pop_back();
}
