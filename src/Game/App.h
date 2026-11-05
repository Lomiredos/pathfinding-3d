#pragma once

#include "../cpu-core/cpu_mesh.h"
#include "../pf-grid/Grid.h"
#include "GCell.h"


#include "Player.h"
#include "CameraDirector.h"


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
    float m_cellSize = 1.f;
    cpu_mesh m_cube;
    cpu_mesh m_sphere;

    cpu_font m_font;
    Player* m_player;

    cpu_mesh m_treatMesh;
    cpu_entity* m_treat;
    int m_treatIndex = -1;
    int m_score = 0;

    CameraDirector m_camera;
    XMFLOAT3 m_camTarget;
    float m_camAngle = 0.f;       // angle actuel (0 = cote sud, +90 deg = cote a droite)
    float m_camFrom = 0.f;        // angle au debut de la rotation
    float m_camTo = 0.f;          // angle vise
    float m_camT = 1.f;           // avancement de la rotation (1 = finie)
    float m_camDuration = 0.7f;
    float m_camStartVel = 0.f;    // vitesse angulaire au debut de la rotation (rad/s)
    float m_camVel = 0.f;         // vitesse angulaire actuelle
    int m_camRotDir = 0;          // sens de la rotation en cours (+1 droite, -1 gauche)
    int m_camSide = 0;            // nombre de quarts de tour de la cam (0..3)
    float m_camDist = 20.f;
    float m_camHeight = 15.f;
    int m_rStickDir = 0;          // pour ne tourner qu'une fois par poussee
};
