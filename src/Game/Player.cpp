#include "pch.h"
#include "Player.h"

#include <cmath>

bool Player::tryDir(int _index, Direction _d)
{
    XMFLOAT3 dir;
    int col = _index % m_grid->size;
    int row = _index / m_grid->size;

    switch (_d)
    {
    case (Direction::Up):
        dir = {0, 0, 1};
        row++;
        break;
    case (Direction::Down):
        dir = {0, 0, -1};
        row--;
        break;
    case (Direction::Left):
        dir = {-1, 0, 0};
        col--;
        break;
    case (Direction::Right):
        dir = {1, 0, 0};
        col++;
        break;
    default:
        return false;
    }

    bool inside = col >= 0 && col < m_grid->size && row >= 0 && row < m_grid->size;
    if (!inside || !m_grid->CanCross(_index, col + row * m_grid->size))
        return false;

    m_entity->transform.LookTo(dir);
    m_target = {col * m_cellSize, row * m_cellSize};
    m_dir = _d;
    m_speed = 5.f;
    return true;
}

void Player::changeDir(int _index)
{
    if (tryDir(_index, m_lastInput))
        return;
    if (tryDir(_index, m_dir))
        return;
    m_speed = 0.f;
}

int Player::currentIndex() const
{
    int col = (int)std::lround(m_entity->transform.pos.x / m_cellSize);
    int row = (int)std::lround(m_entity->transform.pos.z / m_cellSize);
    return col + row * m_grid->size;
}

void Player::update(float _dt)
{
    float step = m_speed * _dt;

    while (m_speed > 0.f && step > 0.f)
    {
        XMFLOAT3& p = m_entity->transform.pos;
        float dx = m_target.x - p.x;
        float dz = m_target.y - p.z;
        float dist = sqrtf(dx * dx + dz * dz);

        if (step < dist)
        {
            m_entity->transform.Move(step);
            break;
        }

        p.x = m_target.x;
        p.z = m_target.y;
        step -= dist;
        changeDir(currentIndex());
    }
}

void Player::setLastDir(Direction _d) {
    m_lastInput = _d;
}
