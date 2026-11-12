#include "Agent.h"
#include <algorithm>
#include "pf-core/Utils.h"

    template<typename C>
    inline void Agent<C>::PopFront()
    {
        if (m_pathList.empty())
            return;

        V2 ele = m_pathList.front();
        m_pathList.pop_front();

        if (m_patrol || m_target != nullptr || m_stepList.empty())
            return;

        if (ele.x != m_stepList.back()->data->col)
            return;
        if (ele.y != m_stepList.back()->data->row)
            return;

        m_stepList.pop_back();
    }


template<typename C>
template<typename CostFn>
inline void Agent<C>::RecalculPath(Node<C>* _start, Node<C>* _end, CostFn _cost, Grid<C>* _grid, int _mapSize, bool _erase, const bool _addStep)
{
    m_pathList.clear();
    if (m_patrol == false && m_target != nullptr)
    {
        _grid->ResetGrid();
        Node<C>* end = pf::GetPathV2(_start, m_target, _cost);

        std::deque<V2> depile = DepilePath(end);
        m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());
        return;
    }

    if (_erase)
        m_stepList.clear();
    if (_addStep)
        m_stepList.push_front(_end);

    if (m_stepList.empty())
        return;

    for (size_t i = 0; i + 1 < m_stepList.size(); i++)
    {
        _grid->ResetGrid();
        Node<C>* end = pf::GetPathV2(m_stepList[i + 1], m_stepList[i], _cost);

        std::deque<V2> depile = DepilePath(end);
        m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());
    }
    _grid->ResetGrid();
    Node<C>* end = pf::GetPathV2(_start, m_stepList.back(), _cost);

    std::deque<V2> depile = DepilePath(end);
    m_pathList.insert(m_pathList.begin(), depile.begin(), depile.end());
}

template<typename C>
inline void Agent<C>::InvertStepList()
{
    std::reverse(m_stepList.begin(), m_stepList.end());
}