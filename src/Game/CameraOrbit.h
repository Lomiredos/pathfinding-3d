#pragma once

class CameraOrbit
{
private:
    struct Tuning
    {
        float baseDuration = 0.7f;
    };

    Tuning m_tuning;

    float m_angle = 0.f;
    float m_from = 0.f;
    float m_to = 0.f;
    float m_progress = 1.f;
    float m_duration = 0.7f;
    float m_startVelocity = 0.f;
    float m_velocity = 0.f;
    int m_direction = 0;
    int m_side = 0;

    void updateSide();
    void interpolate();

public:
    void rotate(int _dir, int _quarterTurns = 1);
    void update(float _dt);

    void setDuration(float _duration) { m_duration = _duration; }
    void setAngle(float _angle) { m_angle = _angle; }
    void resetDuration() { m_duration = m_tuning.baseDuration; }

    float angle() const { return m_angle; }
    float velocity() const { return m_velocity; }
    float progress() const { return m_progress; }
    int direction() const { return m_direction; }
    int side() const { return m_side; }
    bool isRotating() const { return m_progress < 1.f; }
};
