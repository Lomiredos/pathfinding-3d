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

    void ResetGrid();

    void addNeighBors(int _index);

    void resetNeighbors();
    void updateNeighbors(int _index);

    void setMaxHeight(float _height) { maxHeight = _height; }

    bool CanCross(int _index, int _index2) const;

    void refreshAround(int _index);

    std::vector<int> neighbors4(int _index) const;

    std::vector<bool> floodFill(int _start) const;

    void connectAll(int _start);
};

#include "Grid.inl"
