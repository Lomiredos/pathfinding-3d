#pragma once
#include "pf-core/Node.h"
#include "Cell.h"
#include <vector>
#include <random>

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
        return fabs(map[_index].data->height - map[_index2].data->height) < maxHeight;
    }

};

#include "Grid.inl"
