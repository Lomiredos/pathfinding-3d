#include "cpu-core.h"
#include "pch.h"

#include <utility>
#include <random>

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

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void App::createGrid() {

    for (int i = 0; i < m_grid.size; i++)
    {
        for (int j = 0; j < m_grid.size; j++)
        {
            cpu_entity* e = cpuEngine.CreateEntity();
            e->pMesh = &m_cube;
            e->transform.sca.x = m_cellSize;
            e->transform.sca.y = m_grid.map[i + j * m_grid.size].data->height;
            e->transform.sca.z = m_cellSize;
            e->transform.SetPosition(i * m_cellSize, e->transform.sca.y / 2, j * m_cellSize);
            e->pMaterial = &m_vertMaterial;
            m_grid.map[i + j * m_grid.size].data->entity = e;
            if (m_grid.map[i + j * m_grid.size].data->height <= 0.1f) {
                cpu_entity* t = cpuEngine.CreateEntity();
                t->pMesh = &m_treatMesh;
                t->transform.SetPosition(i * m_cellSize, 0.5f, j * m_cellSize);

                Treat tr{ i + j * m_grid.size , t };

                m_treats.push_back(tr);
            }
        }
    }
}

void App::placeCamera(float _angle)
{
    cpu_camera* cam = cpuEngine.GetCamera();
    XMFLOAT3 center = {m_camTarget.x, m_camHeight, m_camTarget.z};
    XMFLOAT3 axis = {0.f, 1.f, 0.f};

    cam->transform.OrbitAroundAxis(center, axis, m_camDist, -_angle);
    cam->transform.LookAt(m_camTarget.x, m_camTarget.y, m_camTarget.z);
}

void App::rotateCamera(int _dir)
{
    m_camFrom = m_camAngle;
    m_camStartVel = isCameraRotating() ? m_camVel : 0.f;
    m_camTo += _dir * XM_PIDIV2;
    m_camT = 0.f;
    m_camRotDir = _dir;
}

void App::updateCamera(float _dt)
{
    if (m_camT >= 1.f)
        return;

    // les controles basculent une fois au start
    if (m_camT <= 0.f)
    {
        m_camVel = 0.f;
        int side = (int)lroundf(m_camTo / XM_PIDIV2); // l'int le plus proche
        m_camSide = (side % 4 + 4) % 4;               // ba le signe gros
    }

    m_camT = std::min(m_camT + _dt / m_camDuration, 1.f);

    // hxx les solution de l'equation
    float s = m_camT;
    float h00 = 2.f * s * s * s - 3.f * s * s + 1.f;
    float h10 = s * s * s - 2.f * s * s + s;
    float h01 = -2.f * s * s * s + 3.f * s * s;
    m_camAngle = h00 * m_camFrom + h10 * m_camDuration * m_camStartVel + h01 * m_camTo;

    // dxx derivé de h, solution bis
    float d00 = 6.f * s * s - 6.f * s;
    float d10 = 3.f * s * s - 4.f * s + 1.f;
    float d01 = -6.f * s * s + 6.f * s;
    m_camVel = (d00 * m_camFrom + d10 * m_camDuration * m_camStartVel + d01 * m_camTo) / m_camDuration;

    placeCamera(m_camAngle);

}

Direction App::toCameraDir(Direction _d) const
{
    if (_d == Direction::Count)
        return _d;
    return (Direction)(((int)_d + m_camSide) % (int)Direction::Count);
}

int App::findSpawnIndex(int _col, int _row) const
{
    auto isFree = [this](int _c, int _r)
    {
        if (_c < 0 || _c >= m_grid.size || _r < 0 || _r >= m_grid.size)
            return false;
        return m_grid.map[_c + _r * m_grid.size].data->height == 0.f;
    };

    int best = _col + _row * m_grid.size;
    int bestDist = std::numeric_limits<int>::max();

    for (int r = 0; r < m_grid.size; r++)
    {
        for (int c = 0; c < m_grid.size; c++)
        {
            if (!isFree(c, r))
                continue;

            int dist = (c - _col) * (c - _col) + (r - _row) * (r - _row);
            if (dist < bestDist)
            {
                bestDist = dist;
                best = c + r * m_grid.size;
            }
        }
    }
    return best;
}

void App::ResetGame() {
    
}

void App::OnStart()
{


    m_vertTexture.Load("../../res/Game/vert.png");
    m_vertMaterial.pTexture = &m_vertTexture;

    m_bleuTexture.Load("../../res/Game/bleu.png");
    m_bleuMaterial.pTexture = &m_bleuTexture;


    m_light.dir = { 0., 1., 1. };
    m_light.ambient = 0.5f;

    cpuDevice.SetLight(&m_light);
    m_cube.CreateCube(0.5f, CPU_WHITE);
    m_sphere.CreateSphere(0.5f, 5, 5, CPU_RED);

    m_camTarget = {m_grid.size / 2.f, 0.f, m_grid.size / 2.f};
    placeCamera(m_camAngle);

    m_font.Create(16);

    for (int i = 0; i < 5; i++) {
        Enemy* enemy = new Enemy;
        enemy->CreateEnemy(m_cellSize);

        m_enemies.push_back(enemy);
    }

    int spawn = findSpawnIndex(10, 10);
    m_treatMesh.CreateSphere(0.25f, 5, 5, CPU_ORANGE);

    m_grid.setMaxHeight(0.5f);
    m_grid.connectAll(spawn);
    createGrid();

    int spawnCol = spawn % m_grid.size;
    int spawnRow = spawn / m_grid.size;
    m_player = new Player(&m_sphere, &m_grid, m_cellSize, spawnCol * m_cellSize, spawnRow * m_cellSize);

}

void App::updateGrid() {
    float dt = cpuTime.delta;

    for (size_t i = 0; i < m_grid.size * m_grid.size; i++) {
        m_grid.map[i].data->update(dt);
    }
}

int App::toIndex(int row, int col) const {
    return row * m_grid.size + col;
}

void App::getNextLayerDestruction() {
    const int side = m_destroyCount;
    if (side <= 0) return;                      

    const int first = (m_grid.size - side) / 2; 
    const int last = first + side - 1;         


    for (int c = first; c <= last; c++) {
        m_indexToMakeFall.push_back(toIndex(first, c));
        if (last != first)                     
            m_indexToMakeFall.push_back(toIndex(last, c));
    }

    for (int r = first + 1; r < last; r++) {
        m_indexToMakeFall.push_back(toIndex(r, first));
        m_indexToMakeFall.push_back(toIndex(r, last));
    }

    m_destroyCount -= 2;
}

int App::findTreatAt(int _index) {

    for (size_t i = 0; i < m_treats.size(); i++) {
        if (m_treats[i].index == _index)
            return i;
    }
    return -1;
}
void App::OnUpdate()
{

    updateGrid();
    

    cpu_input& input = cpuInput.GetInstance();

    XMFLOAT2 Lstick = input.xi.GetLeftStick();
    XMFLOAT2 Rstick = input.xi.GetRightStick();

    if (input.IsUpPressed() || Lstick.y < -0.3f)
    {
        m_player->setLastDir(toCameraDir(Direction::Up));
    }
    if (input.IsDownPressed() || Lstick.y > 0.3f)
    {
        m_player->setLastDir(toCameraDir(Direction::Down));
    }
    if (input.IsLeftPressed() || Lstick.x < -0.3f)
    {
        m_player->setLastDir(toCameraDir(Direction::Left));
    }
    if (input.IsRightPressed() || Lstick.x > 0.3f)
    {
        m_player->setLastDir(toCameraDir(Direction::Right));
    }

    if (input.IsBackPressed()) {
        m_treats.clear();
    }
 

    int rDir = Rstick.x > 0.5f ? 1 : Rstick.x < -0.5f ? -1 : 0;
    bool canRotate = !isCameraRotating() || rDir == m_camRotDir;
    if (canRotate && rDir != 0 && rDir != m_rStickDir)
        rotateCamera(rDir);
    m_rStickDir = rDir;

    updateCamera(cpuTime.delta);


    m_light.dir = cpuEngine.GetCamera()->transform.dir;

    if (!m_player->isMoving())
        m_player->changeDir(m_player->currentIndex());

    m_player->update(cpuTime.delta);


    if (m_treats.empty() && m_gameMode == GameType::Normal) {
        m_gameMode = GameType::Run;
        m_exitIndex = findSpawnIndex(m_grid.size / 2, m_grid.size / 2);
        m_grid.map[m_exitIndex].data->entity->pMaterial = &m_bleuMaterial;
        m_destroyCount = m_grid.size;
        getNextLayerDestruction();
    }

    if (m_gameMode == GameType::Run && m_player->currentIndex() == m_exitIndex) {
        ResetGame();
    }

    if (m_gameMode == GameType::Run && m_grid.map[m_player->currentIndex()].data->entity->transform.pos.y + m_grid.map[m_player->currentIndex()].data->height / 2 > m_grid.maxHeight) {
        Lose();
    }

    if (m_gameMode == GameType::Run && m_indexToMakeFall.empty() == false) {
        if (m_wallFallTimer >= m_wallFallInter) {
            m_wallFallTimer -= m_wallFallInter;
            int index = rand() % m_indexToMakeFall.size();
            m_grid.map[m_indexToMakeFall[index]].data->vel = { 0.f, -7.f, 0.f };
            m_indexToMakeFall.erase(m_indexToMakeFall.begin() + index);
        }
        else {
            m_wallFallTimer += cpuTime.delta;
        }
    }
    else {
        getNextLayerDestruction();
    }

    int index = findTreatAt(m_player->currentIndex());
    if (index != -1) {
        cpuEngine.Release(m_treats[index].entity);
        m_treats.erase(m_treats.begin() + index);

        if (m_player->currentIndex() == index)
        {
            m_score++;
        }

    }
        for (int i = 0; i < m_enemies.size(); i++) {
            m_enemies[i]->Update();
        }

}

void App::OnExit()
{

    delete(m_player);
    //delete(m_enemy);
   
    // YOUR CODE HERE
}

void App::OnRender(int pass)
{
    if (pass != CPU_PASS_UI_END)
        return;

    // debug
    std::string info = "Score : " + CPU_STR(m_score);
    cpuDevice.DrawText(&m_font, info.c_str(), 10, 10);
}

void App::MyPixelShader(cpu_ps_io& io)
{
    // YOUR CODE HERE
    io.color = io.p.color;
}
