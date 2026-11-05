#include "pch.h"
#include "Player.h"

void Player::changeDir(int _index)
{
    XMFLOAT3 dir;
    switch (m_lastInput) {
    case (Direction::Up):
        dir = { 0, 0, 1 };
        m_entity->transform.LookTo(dir);
        if (m_grid->CanCross(_index, _index +   m_grid->size))
            m_speed = 5.f;
        else
            m_speed = 0.f;
        break;
    case (Direction::Down):
        dir = { 0, 0, -1 };
        m_entity->transform.LookTo(dir);

        if (m_grid->CanCross(_index, _index - m_grid->size))
            m_speed = 5.f;
        else
            m_speed = 0.f;
        break;
    case (Direction::Left):
        dir = { -1, 0, 0 };
        m_entity->transform.LookTo(dir);

        if (m_grid->CanCross(_index, _index + 1))
            m_speed = 5.f;
        else
            m_speed = 0.f;
        break;
    case (Direction::Right):
        dir = { 1, 0, 0 };
        m_entity->transform.LookTo(dir);

        if (m_grid->CanCross(_index, _index - 1))
            m_speed = 5.f;
        else
            m_speed = 0.f;
        break;
    }


}


void Player::update(float _dt) {
    m_entity->transform.Move(m_speed * _dt);
}

void Player::setLastDir(Direction _d) {
    m_lastInput = _d;
}
