#pragma once
#include "../pf-core/Node.h"
#include "Cell.h"
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

namespace {
    int getIndex(const Cell* _c, int _size) {
        return _c->col + _c->row * _size;
    }
}

template <typename C> // C must derive from Cell
struct Grid
{
    std::vector<Node<C>> map;

    int size;
    bool allowDiags = true;
    float maxHeight = 3.f;


    Grid(int _size);

    void ResetGrid()
    {
        for (size_t i = 0; i < size * size; i++)
        {
            map[i].visited = false;
            map[i].from = nullptr;
            map[i].dist = std::numeric_limits<float>::infinity();
        }
    }

    void addNeighBors(int _index)
    {
        map[_index].neighbors.clear();
        const std::vector<std::pair<int, int>> mods{ {0, -1}, {-1, 0}, {1, 0}, {0, 1} }; // 4 copains

        for (const std::pair<int, int>& mod : mods) {

            if (mod.second == -1 && map[_index].data->row == 0)        continue; // si on est la ligne du bas et qu'on va en bas
            if (mod.second == 1  && map[_index].data->row == size - 1) continue; // ligne bas + bas
            if (mod.first == -1  && map[_index].data->col == 0)        continue; // col gauche + gauche
            if (mod.first == 1   && map[_index].data->col == size - 1) continue; // col droite + droite

            int newIndex = _index + 1 * mod.first + size * mod.second;

           
            if (CanCross(_index, newIndex))
                map[_index].neighbors.push_back(&map[newIndex]);

        }
    }

    void resetNeighbors()
    {
        for (size_t i = 0; i < size * size; i++)
        {
                addNeighBors(i);
        }
    }
    void updateNeighbors(int _index) {
        addNeighBors(_index);
        for (auto n : map[_index].neighbors) {
            addNeighBors(getIndex(n->data, size));
        }
    }

    void setMaxHeight(float _height) { maxHeight = _height; }

    bool CanCross(int _index, int _index2) const
    {
        if (map[_index].data->isWalkable == false || map[_index2].data->isWalkable == false)
            return false;
        return fabs(map[_index].data->height - map[_index2].data->height) < maxHeight;
    }

    void refreshAround(int _index)
    {
        addNeighBors(_index);
        for (int n : neighbors4(_index))
            addNeighBors(n);
    }

    std::vector<int> neighbors4(int _index) const
    {
        std::vector<int> result;
        int col = _index % size;
        int row = _index / size;
        if (col > 0)
            result.push_back(_index - 1);
        if (col < size - 1)
            result.push_back(_index + 1);
        if (row > 0)
            result.push_back(_index - size);
        if (row < size - 1)
            result.push_back(_index + size);
        return result;
    }

    std::vector<bool> floodFill(int _start) const
    {
        std::vector<bool> reached(size * size, false);
        std::vector<int> stack{_start};
        reached[_start] = true;
        while (!stack.empty())
        {
            int i = stack.back();
            stack.pop_back();
            for (int n : neighbors4(i))
            {
                if (!reached[n] && CanCross(i, n))
                {
                    reached[n] = true;
                    stack.push_back(n);
                }
            }
        }
        return reached;
    }

    void connectAll(int _start)
    {
        float floor = map[_start].data->height;

        while (true)
        {
            std::vector<bool> reached = floodFill(_start);

            std::vector<int> walls;
            std::vector<int> bridges;
            bool closedLeft = false;

            for (int i = 0; i < size * size; i++)
            {
                if (reached[i])
                    continue;

                if (CanCross(_start, i))
                {
                    closedLeft = true; // case au sol mais pas atteinte : zone fermee
                    continue;
                }

                int col = i % size;
                int row = i / size;
                if (col == 0 || col == size - 1 || row == 0 || row == size - 1)
                    continue;

                bool touchReached = false;
                bool touchClosed = false;
                for (int n : neighbors4(i))
                {
                    if (reached[n])
                        touchReached = true;
                    else if (CanCross(_start, n))
                        touchClosed = true;
                }
                if (!touchReached)
                    continue;

                walls.push_back(i);
                if (touchClosed)
                    bridges.push_back(i);
            }

            if (!closedLeft || walls.empty())
                break;

            std::vector<int>& candidates = bridges.empty() ? walls : bridges;
            map[candidates[rand() % candidates.size()]].data->height = floor;
        }

        resetNeighbors();
    }
};

#include "Grid.inl"
