#pragma once

class CameraShake
{
private:
    struct Wave
    {
        float mainFrequency;
        float detailFrequency;
        float phase;
    };

    struct Tuning
    {
        float amplitude = 0.06f;
        float detailWeight = 0.5f;
        Wave x{ 31.f, 53.f, 0.f };
        Wave y{ 37.f, 61.f, 1.f };
        Wave z{ 29.f, 47.f, 2.f };
    };

    Tuning m_tuning;

    XMFLOAT3 m_offset{ 0.f, 0.f, 0.f };
    float m_time = 0.f;

    float sample(const Wave& _wave) const;

public:
    void update(float _dt);
    void stop();

    const XMFLOAT3& offset() const { return m_offset; }
};
