#pragma once

class Cell {
public:
    int row, col;
    float height;

    bool taken = false;
    bool isWalkable = true;
    Cell(int _row, int _col, float _height) : row(_row), col(_col), height(_height) {}
};
