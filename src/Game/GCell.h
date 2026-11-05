#pragma once

#include "../pf-grid/Cell.h"
#include "../cpu-engine/cpu_entity.h"

class GCell : public Cell {
public:
    cpu_entity* entity;

    GCell(int _row, int _col, float _height) : Cell(_row, _col, _height) {}

};
