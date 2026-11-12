#pragma once
#include <algorithm>
#include <deque>
#include <limits>
#include <utility>
#include <vector>

#include "pf-core/Utils.h"
#include "Grid.h"
#include "GridAgent.h"

template<typename C>
class AgentManager
{
private:
    Grid<C>* m_grid;
    std::vector<GridAgent> m_agents;
    std::vector<int> m_occupant;

    struct Tuning
    {
        float climbCost = 1.f;
        float descentCost = 0.5f;
        float agentSpeed = 4.f;
    };

    Tuning m_tuning;

    int indexOf(const Node<C>* _node) const { return _node->data->col + _node->data->row * m_grid->size; }
    int origin(const GridAgent& _agent) const { return _agent.next != -1 ? _agent.next : _agent.cell; }

    void stop(GridAgent& _agent);
    bool repath(GridAgent& _agent, int _avoid = -1);

    bool advanceRoute(GridAgent& _agent);
    void arrive(GridAgent& _agent);
    bool acceptsTarget(int _id, int _target) const;
    void step(GridAgent& _agent, float _dt);
    bool detour(GridAgent& _agent);
    void resolveBlocks();
    void onTerrainChanged();
    bool inside(int _index) const { return _index >= 0 && _index < (int)m_occupant.size(); }

public:
    explicit AgentManager(Grid<C>* _grid) : m_grid(_grid), m_occupant(_grid->size * _grid->size, -1) {}

    bool findPath(int _from, int _to, int _avoid, GridAgent* _debug, std::deque<int>& _out) const;
    int spawn(int _index);

    bool setDestination(int _id, int _target);
    bool addWaypoint(int _id, int _target);
    bool setRoute(int _id, const std::vector<int>& _points, bool _patrol);

    void halt(int _id) { stop(m_agents[_id]); }
    void setSpeed(int _id, float _cellsPerSecond) { m_agents[_id].speed = _cellsPerSecond; }

    bool reached(int _id) const;

    void clear();

    void collapse(const std::vector<int>& _cells);

    void setSlopeCosts(float _climb, float _descent);
    void setPatrol(int _id, bool _patrol);

    void update(float _dt);

    bool setObstacle(int _index, bool _blocked);
    void setHeight(int _index, float _height);
    void setMaxHeight(float _height);

    int agentAt(int _index) const { return inside(_index) ? m_occupant[_index] : -1; }
    const std::vector<GridAgent>& agents() const { return m_agents; }
    const GridAgent& agent(int _id) const { return m_agents[_id]; }
    Grid<C>* grid() const { return m_grid; }
};

#include "AgentManager.inl"
