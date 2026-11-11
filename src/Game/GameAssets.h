#pragma once

struct GameAssets
{
    cpu_mesh cube;
    cpu_mesh sphere;
    cpu_mesh treat;
    cpu_mesh ring;
    cpu_mesh alert;
    cpu_mesh question;
    cpu_mesh anger;

    cpu_texture exitTexture;

    cpu_material groundMaterial;
    cpu_material exitMaterial;
    cpu_material ringMaterial;
    cpu_material edgeMaterial;

    void load();

private:
    void buildAlert();
    void buildQuestion();
    void buildAnger();
};
