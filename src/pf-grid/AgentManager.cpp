#include "AgentManager.h"

void AgentManager::UpdateAgents()
{
    for (int i = 0; i < m_agentList.size(); i++)
    {
        m_agentList[i]->MoveToNext();
    }
}


void AgentManager::AddAgent(Agent* _agent)
{
    //TODO =>  Trier les agents en fonctions de leurs priorité
    m_agentList.push_back(_agent);
}
