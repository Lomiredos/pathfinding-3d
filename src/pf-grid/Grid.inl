#pragma once

#include "Grid.h"

#define FNL_IMPL
#include "FastNoiseLite.h"


template<typename C>
Grid<C>::Grid(int _size) : size(_size)
{
    fnl_state noise = fnlCreateState();
    noise.seed = time(NULL);
    noise.frequency = 0.25f;



    for (size_t i = 0; i < _size * _size; i++) {
        Node<C> node;
        C* cell = new C(i / size, i % size, fnlGetNoise2D(&noise, i / size, i % size) < 0.5f ? 0 : 1);
        node.data = cell;
        map.push_back(node);
    }
    resetNeighbors();
}
