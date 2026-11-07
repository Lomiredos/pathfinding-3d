#pragma once

#include "../pf-grid/Cell.h"
#include "../cpu-engine/cpu_entity.h"

class GCell : public Cell {
public:
    cpu_entity* entity = nullptr;

    XMFLOAT3 vel{ 0, 0, 0 };

    GCell(int _row, int _col, float _height) : Cell(_row, _col, _height) {}

    float top() const { return entity->transform.pos.y + entity->transform.sca.y / 2; }

    void update(float _dt) {
        
        entity->transform.pos.x += vel.x * _dt;
        entity->transform.pos.y += vel.y * _dt;
        entity->transform.pos.z += vel.z * _dt;
    }

};
