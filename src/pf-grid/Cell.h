#pragma once

struct Cell {
    int row, col;
    float height;

    bool taken = false;
    bool isWalkable;
};
