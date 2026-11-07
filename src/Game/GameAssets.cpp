#include "cpu-render.h"
#include "pch.h"
#include "GameAssets.h"

void GameAssets::load()
{
    cube.CreateCube(0.5f, CPU_WHITE);
    sphere.CreateSphere(0.5f, 5, 5, CPU_RED);
    treat.CreateSphere(0.25f, 5, 5, CPU_ORANGE);
    ring.CreateTube(0.03f, 0.45f, 16, { 0.4f, 0.8f, 1.f });

    groundTexture.Load("../../res/Game/vert.png");
    groundMaterial.pTexture = &groundTexture;

    exitTexture.Load("../../res/Game/bleu.png");
    exitMaterial.pTexture = &exitTexture;


    ringMaterial.lighting = CPU_LIGHTING_UNLIT;
}
