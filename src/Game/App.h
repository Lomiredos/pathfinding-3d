  #pragma once

#include "../cpu-core/cpu_mesh.h"
#include "../pf-grid/Grid.h"
#include "GCell.h"
#include "Enemy.h"


class App
{
public:
    App();
    virtual ~App();

    static App& GetInstance() { return *s_pApp; }

    void OnStart();
    void OnUpdate();
    void OnExit();
    void OnRender(int pass);

    Grid<GCell>* GetGrid() { return &m_grid; }

    static void MyPixelShader(cpu_ps_io& io);

private:
    void createGrid();


    inline static App* s_pApp = nullptr;
    Grid<GCell> m_grid{ 20 };

    Enemy* m_enemy;

    cpu_mesh m_cube;
    cpu_mesh m_plane;
};
