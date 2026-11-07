#pragma once

struct GameAssets
{
    cpu_mesh cube;
    cpu_mesh sphere;
    cpu_mesh treat;
    cpu_mesh ring;

    cpu_texture groundTexture;
    cpu_texture exitTexture;

    cpu_material groundMaterial;
    cpu_material exitMaterial;
    cpu_material ringMaterial;

    void load();
};
