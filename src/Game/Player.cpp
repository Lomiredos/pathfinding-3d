#include "pch.h"
#include "Player.h"

#include <cmath>

bool Player::canStep(int _from, int _to) const
{
    return fabs(m_grid->map[_from].data->top() - m_grid->map[_to].data->top()) < m_grid->maxHeight;
}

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
    if (!inside)
        return false;
    if (!canStep(_index, col + row * m_grid->size)) {
        if (m_speed > m_tuning.speed && m_dir == _d) {
            m_tuning.stunTimer = 2.f;
            m_justCrash = true;

        }
        return false;
    }

    m_entity->transform.LookTo(dir);
    m_target = {col * m_cellSize, row * m_cellSize};
    m_fromIndex = _index;
    m_toIndex = col + row * m_grid->size;
    if (m_dir != _d)
        m_speed = m_tuning.speed;
    m_dir = _d;
    return true;
}

void Player::changeDir(int _index)
{
    if (tryDir(_index, m_lastInput))
        return;
    if (tryDir(_index, m_dir))
        return;
    m_speed = 0.f;
    m_fromIndex = m_toIndex = _index;
}

int Player::currentIndex() const
{
    int col = (int)std::lround(m_entity->transform.pos.x / m_cellSize);
    int row = (int)std::lround(m_entity->transform.pos.z / m_cellSize);
    return col + row * m_grid->size;
}

void Player::dash() {
    m_speed = 3 * m_tuning.speed;
}

void Player::update(float _dt)
{
    m_justCrash = false;
    m_tuning.stunTimer -= _dt;
    if (m_tuning.stunTimer > 0.f)
        return;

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
    updateHeight();
}

void Player::updateHeight()
{
    XMFLOAT3& p = m_entity->transform.pos;
    float dx = m_target.x - p.x;
    float dz = m_target.y - p.z;
    float t = 1.f - sqrtf(dx * dx + dz * dz) / m_cellSize;
    t = t < 0.f ? 0.f : t > 1.f ? 1.f : t;

    float from = m_grid->map[m_fromIndex].data->top();
    float to = m_grid->map[m_toIndex].data->top();
    p.y = from + (to - from) * t + m_tuning.radius;
}

void Player::reset(float _x, float _z)
{
    m_entity->transform.pos = { _x, m_tuning.radius, _z };
    m_target = { _x, _z };
    m_speed = 0.f;
    m_dir = Direction::Count;
    m_lastInput = Direction::Count;
    m_fromIndex = m_toIndex = currentIndex();
}

void Player::setLastDir(Direction _d) {
    m_lastInput = _d;
}
