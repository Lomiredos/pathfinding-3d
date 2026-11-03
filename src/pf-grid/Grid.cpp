#include "Grid.h"
#include <random>
#include <algorithm>


int getIndex(const Cell* _c, int _size) {
    return _c->col + _c->row * _size;
}

bool isDiagFree(const std::vector<Node<Cell>>& _grid, int _index, std::pair<int, int> _mod, int _gridSize) {
    return _grid[_index + _mod.first * -1].data->isWalkable &&
           _grid[_index + _gridSize * _mod.second * -1].data->isWalkable; // verifie si les deux case a coté de la diag sont ok
}

void addNeighBors(std::vector<Node<Cell>>& _grid, int _index, int _gridSize, bool _allowDiags)
{
    _grid[_index].neighbors.clear();
    std::vector<std::pair<int, int>> mods;

    if (_allowDiags)
        mods = {{-1, -1}, {0, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}}; // 8 copains
    else
        mods = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}}; // 4 copains

    for (const std::pair<int, int>& mod : mods) {

        if (mod.second == -1 && _grid[_index].data->row == 0)             continue; // si on est la ligne du bas et qu'on va en bas
        if (mod.second ==  1 && _grid[_index].data->row == _gridSize - 1) continue; // ligne bas + bas
        if (mod.first  == -1 && _grid[_index].data->col == 0)             continue; // col gauche + gauche
        if (mod.first  ==  1 && _grid[_index].data->col == _gridSize - 1) continue; // col droite + droite

        int newIndex = _index + 1 * mod.first + _gridSize * mod.second;

        if (_grid[newIndex].data->isWalkable == false) continue;

        // only check when _allowDiags == true;
        if (std::abs(mod.first) + std::abs(mod.second) == 2) if (isDiagFree(_grid, newIndex, mod, _gridSize) == false) continue;


        _grid[_index].neighbors.push_back(&_grid[newIndex]);

    }
}

bool Grid::isWalkable(int _index) {
    return map[_index].data->isWalkable;
}

Grid::Grid(int _size) : size(_size)
{

    srand(time(NULL));

    //on cree les node avec les datas
    for (size_t i = 0; i < _size * _size; i++) {
        Node<Cell> node;

        Cell* cell = new Cell();
        cell->col = i % _size;
        cell->row = i / _size;
        cell->isWalkable = (cell->col != 0 && cell->col != _size - 1) && (cell->row != 0 && cell->row != _size - 1);
        cell->height = rand() % 2;
        node.data = cell;
        map.push_back(node);
    }

    resetNeighbors();
    // ok normalement ici tout est bon
}

void Grid::ResetGrid() {
    for (size_t i = 0; i < size * size; i++)
    {
        map[i].visited = false;
        map[i].from = nullptr;
        map[i].dist = std::numeric_limits<float>::infinity();
    }
}
void Grid::resetNeighbors()
{
    for (size_t i = 0; i < size * size; i++)
    {
        if (map[i].data->isWalkable)
            addNeighBors(map, i, size, allowDiags);
    }
}

void Grid::updateNeighbors(int _index, bool _dest)
{

    if (_dest) {
        addNeighBors(map, _index, size, allowDiags);
        for (auto n : map[_index].neighbors) {
            addNeighBors(map, getIndex(n->data, size), size, allowDiags);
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
            addNeighBors(map, getIndex(n->data, size), size, allowDiags);
        }
        map[_index].neighbors.clear();
    }
}

void Grid::Switch(int _index, bool _dest) {
    map[_index].data->isWalkable = _dest;
    updateNeighbors(_index, _dest);
}

