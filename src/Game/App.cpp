#include "pch.h"
#include "cpu-core.h"

App::App()
{
    s_pApp = this;
    CPU_CALLBACK_START(OnStart);
    CPU_CALLBACK_UPDATE(OnUpdate);
    CPU_CALLBACK_EXIT(OnExit);
    CPU_CALLBACK_RENDER(OnRender);
}

App::~App()
{
}

void App::OnStart()
{
    srand(time(NULL));

    m_assets.load();
    m_font.Create(16);
    cpuEngine.GetParticleData()->Create(m_tuning.particleCapacity);

    m_light.dir = {0.f, 0.f, 0.f};
    m_light.ambient = m_tuning.lightAmbient;
    cpuDevice.SetLight(&m_light);

    m_level.init(&m_assets);
    m_treats.init(&m_assets);
    m_exit.init(&m_assets);
    m_enemies.init(&m_assets);
    m_ui.init(&m_assets);

    int spawn = m_level.build();
    m_treats.spawnOnFloor(m_level);

    XMFLOAT3 spawnPos = m_level.indexToWorld(spawn);
    m_player = new Player(&m_assets.sphere, m_level.grid(), m_level.cellSize(), spawnPos.x, spawnPos.z);
    m_enemies.spawn(m_level);
    m_transition.init(m_player, &m_level, &m_camera, &m_treats, &m_enemies);

    enterStart();
}

void App::OnUpdate()
{
    float dt = cpuTime.delta;

    handleUiInput();

    switch (m_state)
    {
    case GameState::Pause:
        updatePause(dt);
        break;
    case GameState::Start:
    case GameState::GameOver:
        updateStart(dt);
        break;
    case GameState::Collect:
        updateCollect(dt);
        m_level.update(dt);
        m_enemies.update(m_level, *m_player);
        break;
    case GameState::Escape:
        updateEscape(dt);
        m_level.update(dt);
        m_enemies.update(m_level, *m_player);
        break;
    case GameState::Lost:
        updateLost(dt);
        m_level.update(dt);
        m_enemies.update(m_level, *m_player);
        break;
    case GameState::Transition:
        updateTransition(dt);
        m_level.update(dt);
        m_enemies.update(m_level, *m_player);
        break;
    }

    m_light.dir = m_camera.forward();
    m_ui.UpdateHud(m_score, m_levelNumber);
}

void App::OnExit()
{
    m_enemies.clear();
    delete m_player;
}

void App::OnRender(int pass)
{
    if (pass != CPU_PASS_UI_END)
        return;
    if (m_state == GameState::Pause || m_state == GameState::Start || m_state == GameState::GameOver)
        return;
    drawHud();
}

void App::MyPixelShader(cpu_ps_io& io)
{
    io.color = io.p.color;
}

void App::updatePause(float _dt)
{
    m_ui.Update();
}

void App::updateStart(float _dt)
{
    m_ui.Update();
}

void App::updateCollect(float _dt)
{
    handlePlayerInput();
    handleCheatInput();
    movePlayer(_dt);
    collectTreat();

    m_ui.Update();

    cpu_input& input = cpuInput.GetInstance();
    cpu_camera* cam = cpuEngine.GetCamera();
    if (input.vi.IsKeyPressed('P'))
        cam->fov = 1.0f;
    if (input.vi.IsKeyPressed('M'))
        cam->fov = 0.1f;
    if (input.vi.IsKeyPressed('V'))
        m_enemies.toggleVision();

    if (m_player->haveCrash())
    {
        m_camera.shake().setAmplitude(0.6f, 1.8f);
        m_enemies.hearNoise(m_level, m_player->GetPosition());
    }

    if (m_player->isDashing() || m_player->isStun())
        m_camera.shake().update(_dt);
    else
        m_camera.shake().stop();
    m_camera.gameUpdate(_dt, m_player->GetPosition());

    if (isCaught())
        enterCaught();
    else if (m_treats.isEmpty())
        enterEscape();
}

void App::updateEscape(float _dt)
{
    handlePlayerInput();
    movePlayer(_dt);
    m_exit.update(_dt, m_level);
    m_collapse.update(_dt, m_level);

    if (m_player->haveCrash())
    {
        m_camera.shake().setAmplitude(0.6f, 1.8f);
        m_enemies.hearNoise(m_level, m_player->GetPosition());
    }

    m_camera.shake().update(_dt);
    m_camera.gameUpdate(_dt, m_player->GetPosition());

    if (hasReachedExit())
        enterTransition();
    else if (hasFallenIntoVoid())
        enterLost();
    else if (isCaught())
        enterCaught();
}

void App::updateLost(float _dt)
{
    movePlayer(_dt);
    m_camera.shake().update(_dt);
    m_camera.gameUpdate(_dt, m_player->GetPosition());
    m_exit.update(_dt, m_level);
    m_collapse.update(_dt, m_level);

    m_lostTimer += _dt;
    if (m_lostTimer >= m_tuning.lostDelay)
        enterGameOver();
}

void App::updateTransition(float _dt)
{
    if (!m_transition.update(_dt))
        return;

    m_levelNumber++;
    m_state = GameState::Collect;
}

void App::enterPause()
{
    m_state = GameState::Pause;

    m_ui.EnableButton(RESUME_BUTTON);
    m_ui.EnableButton(QUIT_BUTTON);

    m_ui.DisableButton(PLAY_BUTTON);
    m_ui.DisableButton(SCORE_UI);
    m_ui.DisableButton(LEVEL_UI);

    XMFLOAT3 cam{ 0.0f, 7.5f, 10.0f };
    m_camera.neutralAt(cam);
    
}

void App::enterStart()
{
    m_state = GameState::Start;
    XMFLOAT3 cam{ 0.0f, 7.5f, 10.0f };
    m_camera.neutralAt(cam);
}

void App::enterCollect()
{
    m_state = GameState::Collect;

    m_ui.DisableButton(PLAY_BUTTON);
    m_ui.DisableButton(RESUME_BUTTON);
    m_ui.DisableButton(QUIT_BUTTON);
    m_ui.HideGameOver();

    m_ui.EnableButton(SCORE_UI);
    m_ui.EnableButton(LEVEL_UI);

    m_camera.setTarget(m_level.center());
    m_camera.place();

}

void App::enterEscape()
{
    m_state = GameState::Escape;
    m_exit.open(m_level.findFloorNear(m_level.size() / 2, m_level.size() / 2), m_level);
    m_collapse.start(m_level.size());
}

void App::enterLost()
{
    m_state = GameState::Lost;
    m_lostTimer = 0.f;
    m_player->setLastDir(Direction::Count);
}

void App::enterCaught()
{
    m_camera.shake().setAmplitude(0.6f, 1.8f);
    enterLost();
}

void App::enterTransition()
{
    m_state = GameState::Transition;
    m_exit.close();
    m_collapse.stop();
    m_transition.start();
}

void App::enterGameOver()
{
    m_state = GameState::GameOver;
    m_camera.shake().stop();
    m_ui.ShowGameOver(m_score, m_levelNumber);

    XMFLOAT3 cam{ 0.0f, 7.5f, 10.0f };
    m_camera.neutralAt(cam);
}

void App::restart()
{
    m_exit.close();
    m_collapse.stop();
    m_treats.clear();

    int spawn = m_level.rebuild();
    m_treats.spawnOnFloor(m_level);
    m_enemies.respawn(m_level);
    spawnPlayerAt(spawn);

    m_camera.shake().stop();
    m_camera.place();

    m_score = 0;
    m_levelNumber = 1;
    m_state = GameState::Collect;
}

void App::handleUiInput()
{
    if (m_state == GameState::GameOver)
        return;
    if (cpuInput.vi.IsKeyPressed('T'))
        enterPause();
}

void App::handlePlayerInput()
{
    Direction dir = m_input.readDirection();
    if (dir != Direction::Count)
        m_player->setLastDir(m_camera.toCameraDir(dir));
    if (m_input.wantToDash())
        m_player->dash();  
}

void App::handleCameraInput()
{
    int dir = m_input.readCameraRotation();
    CameraOrbit& orbit = m_camera.orbit();
    bool canRotate = !orbit.isRotating() || dir == orbit.direction();
    if (dir != 0 && canRotate)
        orbit.rotate(dir);
}

void App::handleCheatInput()
{
    if (m_input.isClearTreatsPressed())
        m_treats.clear();
}

void App::movePlayer(float _dt)
{
    if (!m_player->isMoving())
        m_player->changeDir(m_player->currentIndex());
    m_player->update(_dt);
}

void App::collectTreat()
{
    if (m_treats.collectAt(m_player->currentIndex()))
        m_score++;
}

bool App::hasReachedExit() const
{
    return m_player->currentIndex() == m_exit.index();
}

bool App::hasFallenIntoVoid() const
{
    return m_player->GetHeight() < m_tuning.voidHeight;
}

bool App::isCaught() const
{
    return m_enemies.touches(m_player->GetPosition());
}

void App::spawnPlayerAt(int _index)
{
    XMFLOAT3 pos = m_level.indexToWorld(_index);
    m_player->reset(pos.x, pos.z);
}

void App::drawHud()
{
    if (m_state == GameState::Lost)
        cpuDevice.DrawText(&m_font, "Perdu !", 10, 50);
}
