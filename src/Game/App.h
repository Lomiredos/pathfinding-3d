  #pragma once

#include "../cpu-core/cpu_mesh.h"
#include "../pf-grid/Grid.h"
#include "GCell.h"
#include "Enemy.h"


#include "Player.h"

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
    void placeCamera(float _angle);
    void updateCamera(float _dt);
    bool isCameraRotating() const { return m_camT < 1.f; }
    int findSpawnIndex(int _col, int _row) const;
    void placeTreat();
    void rotateCamera(int _dir);
    Direction toCameraDir(Direction _d) const;


    inline static App* s_pApp = nullptr;
    Grid<GCell> m_grid{ 20 };

    std::vector<Enemy*> m_enemies;
    //Enemy* m_enemy;

    float m_cellSize = 1.f;
    cpu_mesh m_cube;
    cpu_mesh m_sphere;

    cpu_font m_font;
    Player* m_player;

    cpu_mesh m_treatMesh;
    cpu_entity* m_treat;
    int m_treatIndex = -1;
    int m_score = 0;

    XMFLOAT3 m_camTarget;
    float m_camAngle = 0.f;
    float m_camFrom = 0.f;
    float m_camTo = 0.f;
    float m_camT = 1.f;
    float m_camDuration = 0.7f;
    float m_camStartVel = 0.f;
    float m_camVel = 0.f;
    int m_camRotDir = 0;
    int m_camSide = 0;
    float m_camDist = 20.f;
    float m_camHeight = 15.f;
    int m_rStickDir = 0;


    friend class Enemy;
};
