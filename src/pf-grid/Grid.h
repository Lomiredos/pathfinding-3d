#pragma once
#include "../pf-core/Node.h"
#include "Cell.h"
#include <vector>

struct Grid {
    std::vector<Node<Cell>> map;

    int size;

    Grid(int _size, int _wallRatio);

    void ResetGrid();

    void Switch(int _index, bool _dest);
private:
    void updateVerticalDiag(int _index, bool _left);
    void updateHorizontalDiag(int _index, bool _up);
    void updateNeighbors(int _index, bool _dest);

    bool isWalkable(int _index);
};
