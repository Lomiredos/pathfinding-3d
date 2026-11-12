#pragma once

#include "EnemyManager.h"
#include "ExitPortal.h"
#include "GameAssets.h"
#include "GameCamera.h"
#include "GameInput.h"
#include "Level.h"
#include "LevelCollapse.h"
#include "LevelTransition.h"
#include "Player.h"
#include "TreatField.h"
#include "Ui.h"

enum class GameState
{
    Start,
    Pause,
    Collect,
    Escape,
    Lost,
    GameOver,
    Transition
};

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

    Grid<GCell>* GetGrid() { return m_level.grid(); }

    static void MyPixelShader(cpu_ps_io& io);

    void enterPause();
    void enterStart();
    void enterCollect();
    void enterEscape();
    void enterLost();
    void enterTransition();
    void enterGameOver();
    void restart();

private:
    void updatePause(float _dt);
    void updateStart(float _dt);
    void updateCollect(float _dt);
    void updateEscape(float _dt);
    void updateLost(float _dt);
    void updateTransition(float _dt);

    void handleUiInput();
    void handlePlayerInput();
    void handleCameraInput();
    void handleCheatInput();
    void movePlayer(float _dt);
    void collectTreat();
    bool hasReachedExit() const;
    bool hasFallenIntoVoid() const;
    bool isCaught() const;
    void enterCaught();
    void spawnPlayerAt(int _index);
    void drawHud();

    struct Tuning
    {
        float voidHeight = -3.f;
        float lostDelay = 2.f;
        int particleCapacity = 2000;
        float lightAmbient = 1.f;
    };

    Tuning m_tuning;

    inline static App* s_pApp = nullptr;

    GameAssets m_assets;
    Level m_level;
    TreatField m_treats;
    LevelCollapse m_collapse;
    ExitPortal m_exit;
    GameCamera m_camera;
    GameInput m_input;
    Ui m_ui;
    LevelTransition m_transition;
    EnemyManager m_enemies;
    Player* m_player = nullptr;

    cpu_font m_font;
    cpu_light m_light;

    GameState m_state = GameState::Start;
    int m_score = 0;
    int m_levelNumber = 1;
    float m_lostTimer = 0.f;
};
