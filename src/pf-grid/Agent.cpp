#include "Agent.h"


Node<Cell>* Agent::MoveToNext()
{
    //Si le chemin est vide
    if (m_pathList.size() <= 1)
        return nullptr;

    if (m_pathList[1]->data->taken)
        return nullptr;

    m_pathList.front()->data->taken = false;
    m_pathList.pop_front();

    m_pathList.front()->data->taken = true;
    return m_pathList.front(); 
}

//bool Agent::IsInList(Agent* _who)
//{
//    if (m_priorityList.size() == 0)
//        return false;
//
//    for (int i = 0; i < m_priorityList.size(); i++)
//    {
//        if (m_priorityList[i] == _who)
//            return true;
//    }
//    return false;
//}
