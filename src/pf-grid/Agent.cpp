#include "Agent.h"

void Agent::InvertStepList()
{
    std::deque<Node<Cell>*> result;

    for (int i = 0; i < m_stepList.size(); i++)
    {
        result.push_back(m_stepList);


    }



    while (m_pathList.size() > 0)
    {
        V2 vect{ _endNode->data->col , _endNode->data->row };
        result.push_front(vect);

        _endNode = _endNode->from;
    }
    return result;
  

}
