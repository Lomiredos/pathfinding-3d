#include "pch.h"
#include "GameInput.h"

Direction GameInput::readDirection() const
{
    cpu_input& input = cpuInput.GetInstance();
    XMFLOAT2 stick = input.xi.GetLeftStick();

    Direction dir = Direction::Count;
    if (input.IsUpPressed() || stick.y < -m_tuning.moveDeadZone)
        dir = Direction::Up;
    if (input.IsDownPressed() || stick.y > m_tuning.moveDeadZone)
        dir = Direction::Down;
    if (input.IsLeftPressed() || stick.x < -m_tuning.moveDeadZone)
        dir = Direction::Left;
    if (input.IsRightPressed() || stick.x > m_tuning.moveDeadZone)
        dir = Direction::Right;
    return dir;
}

bool GameInput::isActionPressed() const
{
    cpu_input& input = cpuInput.GetInstance();
    if (input.IsActionPressed() || input.xi.IsButtonPressed(CPU_XINPUT_A))
        return true;

    return false;
}

bool GameInput::wantToDash() const
{
    cpu_input& input = cpuInput.GetInstance();

    return input.xi.IsButtonPressed(CPU_XINPUT_B) || input.xi.IsButton(CPU_XINPUT_B) || input.vi.IsKey('E');
}

int GameInput::readCameraRotation() 
{
    XMFLOAT2 stick = cpuInput.GetInstance().xi.GetRightStick();
    int current = stick.x > m_tuning.rotateDeadZone ? 1 : stick.x < -m_tuning.rotateDeadZone ? -1 : 0;
    int pressed = current != m_lastRotateStick ? current : 0;
    m_lastRotateStick = current;
    return pressed;
}

bool GameInput::isClearTreatsPressed() const
{
    return cpuInput.GetInstance().vi.IsKeyPressed(VK_SPACE);
}
