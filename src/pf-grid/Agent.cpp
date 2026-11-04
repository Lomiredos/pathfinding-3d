#include "Agent.h"

void Agent::InvertStepList()
{
    std::deque<Node<Cell>*> result;

    for (int i = 0; i < m_stepList.size(); i++)
    {
        result.push_back(m_stepList.front());
    }
    m_stepList = result;
}
