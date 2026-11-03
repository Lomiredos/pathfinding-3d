#include "Grid.h"
#include <random>
#include <algorithm>


int getIndex(const Cell* _c, int _size) {
    return _c->col + _c->row * _size;
}

bool isDiagFree(const std::vector<Node<Cell>>& _grid, int _index, std::pair<int, int> _mod, int _gridSize) {
    return _grid[_index + _mod.first * -1].data->isWalkable && _grid[_index + _gridSize * _mod.second * -1].data->isWalkable;
}

void addNeighBors(std::vector<Node<Cell>>& _grid, int _index, int _gridSize) {
    _grid[_index].neighbors.clear();
    const std::vector<std::pair<int, int>> mods{ {-1, -1}, {0, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1} }; // 8 copains

    for (const std::pair<int, int>& mod : mods) {

        if (mod.second == -1 && _grid[_index].data->row == 0)             continue; // si on est la ligne du bas et qu'on va en bas
        if (mod.second ==  1 && _grid[_index].data->row == _gridSize - 1) continue; // ligne bas + bas
        if (mod.first  == -1 && _grid[_index].data->col == 0)             continue; // col gauche + gauche
        if (mod.first  ==  1 && _grid[_index].data->col == _gridSize - 1) continue; // col droite + droite

        int newIndex = _index + 1 * mod.first + _gridSize * mod.second;

        if (_grid[newIndex].data->isWalkable == false) continue;

        if (std::abs(mod.first) + std::abs(mod.second) == 2) if (isDiagFree(_grid, newIndex, mod, _gridSize) == false) continue;


        _grid[_index].neighbors.push_back(&_grid[newIndex]);

    }
}


bool Grid::isWalkable(int _index) {
    return map[_index].data->isWalkable;
}

Grid::Grid(int _size, int _wallRatio) : size(_size) {

    srand(time(NULL));

    //on cree les node avec les datas
    for (size_t i = 0; i < _size * _size; i++) {
        Node<Cell> node;

        Cell* cell = new Cell();
        cell->col = i % _size;
        cell->row = i / _size;
        cell->isWalkable = i == 0 ? true : rand() % _wallRatio != 0 ? true : false;
        cell->height = 0.f;
        node.data = cell;
        map.push_back(node);
    }

    for (size_t i = 0; i < _size * _size; i++) {
        if (map[i].data->isWalkable)
            addNeighBors(map, i, _size);
    }

    //ok normalement ici tout est bon

}

void Grid::ResetGrid() {
    for (size_t i = 0; i < size * size; i++)
    {
        map[i].visited = false;
        map[i].from = nullptr;
        map[i].dist = std::numeric_limits<float>::infinity();
    }
}

void Grid::updateHorizontalDiag(int _index, bool _up) {

    if (isWalkable(_index - 1) && isWalkable(_index + (size * _up ? 1 : -1)) && isWalkable(_index - 1 + (size * _up ? 1 : -1))) {
        map[_index].neighbors.push_back(&map[_index - 1 + (size * _up ? 1 : -1)]);
    }

    if (isWalkable(_index + 1) && isWalkable(_index + (size * _up ? 1 : -1)) && isWalkable(_index + 1 + (size * _up ? 1 : -1))) {
        map[_index].neighbors.push_back(&map[_index - 1 + (size * _up ? 1 : -1)]);
    }
}


void Grid::updateVerticalDiag(int _index, bool _left) {
    if (isWalkable(_index - (1 * _left ? -1 : 1)) && isWalkable(_index - size) && isWalkable(_index - (1 * _left ? -1 : 1) - size)) {
        map[_index].neighbors.push_back(&map[_index - (1 * _left ? -1 : 1) - size]);
    }

    if (isWalkable(_index - (1 * _left ? -1 : 1)) && isWalkable(_index + size) && isWalkable(_index - (1 * _left ? -1 : 1) + size)) {
        map[_index].neighbors.push_back(&map[_index - (1 * _left ? -1 : 1) + size]);
    }
}

void Grid::updateNeighbors(int _index, bool _dest) {
    if (_dest) {
        addNeighBors(map, _index, size);
        for (auto n : map[_index].neighbors) {
            addNeighBors(map, getIndex(n->data, size), size);
        }
     }
    else {

        Node<Cell>* target = &map[_index];

        for (auto n : map[_index].neighbors) {
            n->neighbors.erase(
                std::remove_if(n->neighbors.begin(), n->neighbors.end(), [target](const Node<Cell>* node) {
                    return node == target;
                    }),
                n->neighbors.end()
            );
        }
        for (auto n : map[_index].neighbors) {
            addNeighBors(map, getIndex(n->data, size), size);
        }
        map[_index].neighbors.clear();
    }
}

void Grid::Switch(int _index, bool _dest) {
    map[_index].data->isWalkable = _dest;
    updateNeighbors(_index, _dest);
}

