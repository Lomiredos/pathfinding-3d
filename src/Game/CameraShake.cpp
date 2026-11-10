#include "pch.h"
#include "CameraShake.h"

#include <cmath>

void CameraShake::update(float _dt)
{
    if (m_tuning.amplitude != m_tuning.baseAmplitude) {
        m_tuning.timePassed += _dt;
        float t = std::min(m_tuning.timePassed / m_tuning.timeToReset, 1.f);
        m_tuning.amplitude = m_tuning.baseAmplitude + t * (m_tuning.baseAmplitude - m_tuning.targetAmplitude) * ((m_tuning.baseAmplitude - m_tuning.targetAmplitude) > 0 ? -1 : 1);
    }

    m_time += _dt;
    m_offset.x = sample(m_tuning.x);
    m_offset.y = sample(m_tuning.y);
    m_offset.z = sample(m_tuning.z);

}

void CameraShake::stop()
{
    m_offset = { 0.f, 0.f, 0.f };
    m_time = 0.f;
}

float CameraShake::sample(const Wave& _wave) const
{
    float main = sinf(m_time * _wave.mainFrequency + _wave.phase);
    float detail = sinf(m_time * _wave.detailFrequency);
    return m_tuning.amplitude * (main + m_tuning.detailWeight * detail);
}
