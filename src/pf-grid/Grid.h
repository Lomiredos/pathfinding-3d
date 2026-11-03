#pragma once
#include "../pf-core/Node.h"
#include "Cell.h"
#include <vector>

struct Grid {
    std::vector<Node<Cell>> map;

    int size;
    bool allowDiags = true;

    Grid(int _size);

    void ResetGrid();
    void SetDiags(bool _target)
    {
        allowDiags = _target;
        resetNeighbors();
    }
    void Switch(int _index, bool _dest);

private:
    void resetNeighbors();
    void updateNeighbors(int _index, bool _dest);
    bool isWalkable(int _index);
};
