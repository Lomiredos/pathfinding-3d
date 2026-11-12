#include "cpu-render.h"
#include "cpu_global.h"
#include "pch.h"
#include "GameAssets.h"

void GameAssets::load()
{
    cube.CreateCube(0.5f, CPU_WHITE);
    sphere.CreateSphere(0.5f, 5, 5, CPU_RED);
    treat.CreateSphere(0.25f, 5, 5, CPU_ORANGE);
    ring.CreateTube(0.03f, 0.45f, 16, { 0.4f, 0.8f, 1.f });
    buildAlert();
    buildQuestion();
    buildAnger();

    exitTexture.Load("../../res/Game/bleu.png");
    exitMaterial.pTexture = &exitTexture;

    groundMaterial.color = cpu::ToColor(67, 161, 161);

    ringMaterial.lighting = CPU_LIGHTING_UNLIT;
    edgeMaterial.lighting = CPU_LIGHTING_UNLIT;
    groundMaterial.lighting = CPU_LIGHTING_UNLIT;
}

namespace
{
    void addTaperedBox(cpu_mesh& _mesh, float _bottomHalf, float _topHalf, float _bottomY, float _topY, XMFLOAT3 _color)
    {
        const float b = _bottomHalf;
        const float t = _topHalf;
        XMFLOAT3 p0 = { -b, _bottomY, -b };
        XMFLOAT3 p1 = { b, _bottomY, -b };
        XMFLOAT3 p2 = { t, _topY, -t };
        XMFLOAT3 p3 = { -t, _topY, -t };
        XMFLOAT3 p4 = { -b, _bottomY, b };
        XMFLOAT3 p5 = { b, _bottomY, b };
        XMFLOAT3 p6 = { t, _topY, t };
        XMFLOAT3 p7 = { -t, _topY, t };
        _mesh.AddFace(p0, p1, p2, p3, _color);
        _mesh.AddFace(p4, p7, p6, p5, _color);
        _mesh.AddFace(p1, p5, p6, p2, _color);
        _mesh.AddFace(p4, p0, p3, p7, _color);
        _mesh.AddFace(p3, p2, p6, p7, _color);
        _mesh.AddFace(p4, p5, p1, p0, _color);
    }

    void addSegment(cpu_mesh& _mesh, float _x0, float _y0, float _x1, float _y1, float _halfThickness, XMFLOAT3 _color)
    {
        float dx = _x1 - _x0;
        float dy = _y1 - _y0;
        float length = sqrtf(dx * dx + dy * dy) + _halfThickness;

        cpu_mesh box;
        box.CreateCube(0.5f, _color);
        box.Transform(XMMatrixScaling(length, _halfThickness * 2.f, _halfThickness * 2.f) * XMMatrixRotationZ(atan2f(dy, dx)) * XMMatrixTranslation((_x0 + _x1) / 2.f, (_y0 + _y1) / 2.f, 0.f));
        _mesh.AddMesh(box);
    }
}

void GameAssets::buildAlert()
{
    const XMFLOAT3 color = { 1.f, 0.85f, 0.f };
    const float dotRadius = 0.08f;

    cpu_mesh dot;
    dot.CreateSphere(dotRadius, 6, 6, color, color);
    dot.Transform(XMMatrixTranslation(0.f, dotRadius, 0.f));

    alert.Clear();
    alert.AddMesh(dot);
    addTaperedBox(alert, 0.045f, 0.1f, 0.24f, 0.75f, color);
    alert.Optimize();
}

void GameAssets::buildQuestion()
{
    const XMFLOAT3 color = { 0.5f, 0.85f, 1.f };
    const float dotRadius = 0.08f;
    const float thickness = 0.045f;
    const float hookRadius = 0.15f;
    const float hookCenterY = 0.57f;
    const int hookSegments = 10;
    const float hookStart = -XM_PIDIV2;
    const float hookEnd = XM_PI;

    cpu_mesh dot;
    dot.CreateSphere(dotRadius, 6, 6, color, color);
    dot.Transform(XMMatrixTranslation(0.f, dotRadius, 0.f));

    question.Clear();
    question.AddMesh(dot);
    addSegment(question, 0.f, 0.27f, 0.f, hookCenterY - hookRadius, thickness, color);

    for (int i = 0; i < hookSegments; i++)
    {
        float a0 = hookStart + (hookEnd - hookStart) * i / hookSegments;
        float a1 = hookStart + (hookEnd - hookStart) * (i + 1) / hookSegments;
        addSegment(question, cosf(a0) * hookRadius, hookCenterY + sinf(a0) * hookRadius, cosf(a1) * hookRadius, hookCenterY + sinf(a1) * hookRadius, thickness, color);
    }

    question.Optimize();
}

void GameAssets::buildAnger()
{
    const XMFLOAT3 color = { 1.f, 0.1f, 0.1f };
    const float thickness = 0.035f;
    const float corner = 0.2f;
    const float radius = 0.14f;
    const float centerY = 0.3f;
    const int arcSegments = 5;

    anger.Clear();

    for (int quadrant = 0; quadrant < 4; quadrant++)
    {
        float signX = (quadrant == 0 || quadrant == 3) ? 1.f : -1.f;
        float signY = (quadrant < 2) ? 1.f : -1.f;
        float start = XM_PI + XM_PIDIV2 * quadrant;

        for (int i = 0; i < arcSegments; i++)
        {
            float a0 = start + XM_PIDIV2 * i / arcSegments;
            float a1 = start + XM_PIDIV2 * (i + 1) / arcSegments;
            addSegment(anger,
                signX * corner + cosf(a0) * radius, centerY + signY * corner + sinf(a0) * radius,
                signX * corner + cosf(a1) * radius, centerY + signY * corner + sinf(a1) * radius,
                thickness, color);
        }
    }

    anger.Optimize();
}
