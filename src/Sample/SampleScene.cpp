#include "SampleScene.h"
#include "../pf-core/Utils.h"
#include "DummyEntity.h"
#include "InputManager.h"
#include "Debug.h"

#include <iostream>
#include <cmath>

namespace {
    template <typename T>
    bool find(const std::vector<T*, std::allocator<Node<Cell>* >> _vec, const Node<T>* elem) {
        for (auto e : _vec) {
            if (e == elem) return true;
        }
        return false;
    }
}
void SampleScene::fillWall() {
    for (size_t i = 0; i < m_grid.size; i++) {
        for (size_t j = 0; j < m_grid.size; j++) {
            const Cell* cell = m_grid.map[j + i * m_grid.size].data;
            if (cell->isWalkable == false) {
                Debug::DrawRectangle({ j * m_cellWidth + m_cellWidth / 2, i * m_cellHeight + m_cellHeight / 2 }, { m_cellWidth, m_cellHeight }, Color::Red, true);
            }
        }
    }

}
void SampleScene::drawNeighbors() {
    for (size_t i = 0; i < m_grid.size; i++) {
        for (size_t j = 0; j < m_grid.size; j++) {
            const Node<Cell> node = m_grid.map[j + i * m_grid.size];
            if (node.data->isWalkable == false) continue;
            for (const Node<Cell>* neightbor : node.neighbors) {


                Vector2f startPos = { node.data->col * m_cellWidth + m_cellWidth / 2, node.data->row * m_cellHeight + m_cellHeight / 2};
                Vector2f nPos = { neightbor->data->col * m_cellWidth + m_cellWidth / 2, neightbor->data->row * m_cellHeight + m_cellHeight / 2};
                Vector2f trans = nPos - startPos;
                Vector2f midPos = startPos + trans / 3;

                if (trans.Magnitude() * trans.Magnitude() > m_cellHeight * m_cellHeight + m_cellWidth * m_cellHeight) continue;



                Debug::DrawLine(startPos, midPos, Color::Green);
                
            }
        }
    }
}

int SampleScene::getGridIndex(const Vector2f& _Pos) {

    int indexX = _Pos.x / m_cellWidth;
    int indexY = _Pos.y / m_cellHeight;


    return indexX + indexY * m_grid.size;
}

void SampleScene::OnInitialize()
{

    int WindowHeight = GetWindowHeight();
    int WindowWidth = GetWindowWidth();

    m_cellHeight = WindowHeight / m_grid.size;
    m_cellWidth = WindowWidth / m_grid.size;

    m_player = CreateEntity<DummyEntity>(m_cellHeight / 2, Color::Blue);
   
}

void SampleScene::OnUpdate()
{
   
    InputManager* input = InputManager::Get();
    fillWall();
    Vector2f mousePos = input->GetMousePosition();


    if (input->IsKeyUp(SDLK_V)) {
        m_debugMode = !m_debugMode;
    }


    if (input->IsMouseDown(SDL_BUTTON_RIGHT)) {
        int index = getGridIndex(mousePos);
        m_selectState = !m_grid.map[index].data->isWalkable;
    }

    if (input->IsMouseHeld(SDL_BUTTON_RIGHT)) {
        int index = getGridIndex(mousePos);
        m_grid.Switch(index, m_selectState);
    }

    if (input->IsMouseHeld(SDL_BUTTON_LEFT)) {

        int index = getGridIndex(mousePos);
        std::cout << index << std::endl;


        auto valide = [](int _index, int _gridSize) {return _index >= 0 && _index < _gridSize * _gridSize;};

        if (valide(index, m_grid.size)) {
            int playerPos = getGridIndex(m_player->GetPosition());

            m_grid.ResetGrid();

            auto heightComp = [](const Node<Cell>* _a, const Node<Cell>* _b)
                {
                    return std::fabs(_a->data->height - _b->data->height) * 10000 + (_a->data->col != _b->data->col && _a->data->row != _b->data->row) ? sqrt(2) : 1.f;
                };

            Node<Cell>* end = pf::GetPathV2(&m_grid.map[playerPos], &m_grid.map[index], heightComp);

            if (end->from != nullptr) {

                m_positions.clear();
                while (end->from != nullptr) {
                    Vector2f pos;
                    pos.x = end->data->col * m_cellWidth + m_cellWidth / 2;
                    pos.y = end->data->row * m_cellHeight + m_cellHeight / 2;
                    m_positions.push_front(pos);
                    end = end->from;
                }
                
            }
        }
    }

    if (input->IsKeyUp(SDLK_SPACE)) {
        m_player->SetPosition(m_positions.back());
        m_positions.clear();
    }

    if (m_positions.empty() == false) {

        m_player->GoTo({ m_positions[0].x, m_positions[0].y}, 100.f);
        float dist = Vector2f::DistanceSqr(m_player->GetPosition(), { m_positions[0].x, m_positions[0].y });
        if (dist < 0.001f) {
            m_positions.pop_front();
        }

        for (Vector2f p : m_positions) {
            Debug::DrawCircle(p, m_cellWidth / 5, Color::Red, true);
        }
    }

    if (m_debugMode) {
        drawNeighbors();
    }
}
