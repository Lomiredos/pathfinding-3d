#include "AgentManager.h"


template<typename C>
inline void AgentManager<C>::stop(GridAgent& _agent)
{
    _agent.path.clear();
    _agent.state = GridAgent::State::Idle;
    _agent.blocker = -1;
}
template<typename C>
inline bool AgentManager<C>::repath(GridAgent& _agent, int _avoid)
{
    int from = origin(_agent);
    std::deque<int> path;
    if (findPath(from, _agent.destination, _avoid, &_agent, path) == false)
        return false;

    _agent.path = path;
    _agent.blocker = -1;
    _agent.state = path.empty() && _agent.next == -1 ? GridAgent::State::Idle : GridAgent::State::Moving;
    return true;
}
template<typename C>
inline bool AgentManager<C>::advanceRoute(GridAgent& _agent)
{
    int count = (int)_agent.route.size();
    for (int k = 1; k <= count; k++)
    {
        int index = _agent.routeIndex + k;
        if (index >= count)
        {
            if (_agent.patrol == false)
                return false;
            index %= count;
        }

        if (_agent.route[index] == origin(_agent))
            continue;

        _agent.routeIndex = index;
        _agent.destination = _agent.route[index];
        if (repath(_agent))
            return true;
    }
    return false;
}
template<typename C>
inline void AgentManager<C>::arrive(GridAgent& _agent)
{
    if (advanceRoute(_agent) == false)
        stop(_agent);
}
template<typename C>
inline bool AgentManager<C>::acceptsTarget(int _id, int _target) const
{
    if (inside(_target) == false || m_grid->map[_target].data->isWalkable == false)
        return false;

    int occupant = m_occupant[_target];
    return occupant == -1 || occupant == _id || m_agents[occupant].state != GridAgent::State::Idle;
}
template<typename C>
inline void AgentManager<C>::step(GridAgent& _agent, float _dt)
{
    if (_agent.active == false)
        return;

    if (_agent.next != -1)
    {
        _agent.progress += _agent.speed * _dt;
        if (_agent.progress < 1.f)
            return;

        m_occupant[_agent.cell] = -1;
        _agent.cell = _agent.next;
        _agent.next = -1;
        _agent.progress = 0.f;

        if (_agent.state != GridAgent::State::Idle && _agent.cell == _agent.destination)
        {
            arrive(_agent);
            return;
        }
    }

    if (_agent.state == GridAgent::State::Idle)
        return;

    if (_agent.path.empty())
    {
        stop(_agent);
        return;
    }

    int target = _agent.path.front();
    int occupant = m_occupant[target];

    if (occupant == -1)
    {
        _agent.path.pop_front();
        _agent.next = target;
        _agent.blocker = -1;
        _agent.state = GridAgent::State::Moving;
        m_occupant[target] = _agent.id;
        return;
    }

    _agent.state = GridAgent::State::Waiting;
    _agent.blocker = occupant;

    if (target == _agent.destination && m_agents[occupant].state == GridAgent::State::Idle)
        stop(_agent);
}
template<typename C>
inline bool AgentManager<C>::detour(GridAgent& _agent)
{
    if (_agent.path.empty())
        return false;
    return repath(_agent, _agent.path.front());
}
template<typename C>
inline void AgentManager<C>::resolveBlocks()
{
    for (GridAgent& a : m_agents)
    {
        if (a.state != GridAgent::State::Waiting)
            continue;

        GridAgent& b = m_agents[a.blocker];
        bool mutual = b.state == GridAgent::State::Waiting && b.blocker == a.id;
        bool stuck = b.state == GridAgent::State::Idle;

        if (mutual == false && stuck == false)
            continue;
        if (detour(a))
            continue;
        if (mutual && detour(b))
            continue;

        stop(a);
        if (mutual)
            stop(b);
    }
}
template<typename C>
inline void AgentManager<C>::onTerrainChanged()
{
    for (GridAgent& a : m_agents)
    {
        if (a.active == false || a.state == GridAgent::State::Idle)
            continue;
        if (repath(a) == false)
            stop(a);
    }
}
template<typename C>
inline bool AgentManager<C>::findPath(int _from, int _to, int _avoid, GridAgent* _debug, std::deque<int>& _out) const
{
    _out.clear();
    m_grid->ResetGrid();
    if (_avoid != -1)
        m_grid->map[_avoid].visited = true;

    Node<C>* start = &m_grid->map[_from];
    Node<C>* end = &m_grid->map[_to];
    auto cost = [this](const Node<C>* _a, const Node<C>* _b)
    {
        float delta = _b->data->height - _a->data->height;
        return 1.f + (delta > 0.f ? delta * m_tuning.climbCost : -delta * m_tuning.descentCost);
    };

    auto heuristic = [end](const Node<C>* _n)
    {
        return (float)(std::abs(_n->data->col - end->data->col) + std::abs(_n->data->row - end->data->row));
    };

    Node<C>* result = pf::GetPathV3(start, end, cost, heuristic);
    bool found = start == end || result->from != nullptr;

    if (_debug)
    {
        _debug->explored.clear();
        _debug->frontier.clear();
        for (int i = 0; i < m_grid->size * m_grid->size; i++)
        {
            if (i == _avoid)
                continue;
            if (m_grid->map[i].visited)
                _debug->explored.push_back(i);
            else if (m_grid->map[i].dist != std::numeric_limits<float>::infinity())
                _debug->frontier.push_back(i);
        }
    }

    if (found == false)
        return false;

    for (Node<C>* n = end; n != start; n = n->from)
        _out.push_front(indexOf(n));
    return true;
}
template<typename C>
inline int AgentManager<C>::spawn(int _index)
{
    if (inside(_index) == false || m_occupant[_index] != -1 || m_grid->map[_index].data->isWalkable == false)
        return -1;

    GridAgent agent;
    agent.id = (int)m_agents.size();
    agent.cell = _index;
    agent.speed = m_tuning.agentSpeed;
    agent.route = {_index};
    agent.destination = _index;
    m_agents.push_back(agent);
    m_occupant[_index] = agent.id;
    return agent.id;
}
template<typename C>
inline bool AgentManager<C>::setDestination(int _id, int _target)
{
    if (acceptsTarget(_id, _target) == false)
        return false;

    GridAgent& agent = m_agents[_id];
    if (agent.active == false)
        return false;
    int previousDestination = agent.destination;
    agent.destination = _target;

    if (repath(agent) == false)
    {
        agent.destination = previousDestination;
        return false;
    }

    agent.route = {origin(agent), _target};
    agent.routeIndex = 1;
    return true;
}
template<typename C>
inline bool AgentManager<C>::addWaypoint(int _id, int _target)
{
    if (acceptsTarget(_id, _target) == false)
        return false;

    GridAgent& agent = m_agents[_id];
    if (agent.active == false)
        return false;
    bool idle = agent.state == GridAgent::State::Idle;

    if (idle && (agent.patrol == false || agent.route.size() < 2))
        return setDestination(_id, _target);

    agent.route.push_back(_target);
    if (idle)
        advanceRoute(agent);
    return true;
}
template<typename C>
inline bool AgentManager<C>::setRoute(int _id, const std::vector<int>& _points, bool _patrol)
{
    GridAgent& agent = m_agents[_id];
    if (agent.active == false || _points.empty())
        return false;

    agent.route = _points;
    agent.patrol = _patrol;
    agent.routeIndex = -1;
    if (advanceRoute(agent))
        return true;

    stop(agent);
    return false;
}
template<typename C>
inline bool AgentManager<C>::reached(int _id) const
{
    const GridAgent& agent = m_agents[_id];
    return agent.state == GridAgent::State::Idle && agent.next == -1 && agent.cell == agent.destination;
}
template<typename C>
inline void AgentManager<C>::clear()
{
    m_agents.clear();
    std::fill(m_occupant.begin(), m_occupant.end(), -1);
}
template<typename C>
inline void AgentManager<C>::collapse(const std::vector<int>& _cells)
{
    for (int index : _cells)
    {
        if (inside(index) == false)
            continue;

        m_grid->map[index].data->isWalkable = false;
        m_grid->refreshAround(index);

        int occupant = m_occupant[index];
        if (occupant == -1)
            continue;

        GridAgent& agent = m_agents[occupant];
        if (agent.next != -1)
            m_occupant[agent.next] = -1;
        agent.next = -1;
        agent.progress = 0.f;
        stop(agent);

        if (agent.cell == index)
        {
            m_occupant[index] = -1;
            agent.active = false;
        }
    }
    onTerrainChanged();
}
template<typename C>
inline void AgentManager<C>::setSlopeCosts(float _climb, float _descent)
{
    m_tuning.climbCost = _climb;
    m_tuning.descentCost = _descent;
}
template<typename C>
inline void AgentManager<C>::setPatrol(int _id, bool _patrol)
{
    GridAgent& agent = m_agents[_id];
    agent.patrol = _patrol;
    if (_patrol && agent.state == GridAgent::State::Idle && agent.route.size() > 1)
        advanceRoute(agent);
}
template<typename C>
inline void AgentManager<C>::update(float _dt)
{
    for (GridAgent& agent : m_agents)
        step(agent, _dt);
    resolveBlocks();
}
template<typename C>
inline bool AgentManager<C>::setObstacle(int _index, bool _blocked)
{
    if (inside(_index) == false || m_occupant[_index] != -1)
        return false;

    m_grid->map[_index].data->isWalkable = _blocked == false;
    m_grid->refreshAround(_index);
    onTerrainChanged();
    return true;
}
template<typename C>
inline void AgentManager<C>::setHeight(int _index, float _height)
{
    if (inside(_index) == false)
        return;

    m_grid->map[_index].data->height = _height;
    m_grid->refreshAround(_index);
    onTerrainChanged();
}
template<typename C>
inline void AgentManager<C>::setMaxHeight(float _height)
{
    m_grid->setMaxHeight(_height);
    m_grid->resetNeighbors();
    onTerrainChanged();
}