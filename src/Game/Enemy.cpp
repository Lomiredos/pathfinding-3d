#include "pch.h"
#include "Enemy.h"
#include "AgentStates.h"
#include "Level.h"

#include <algorithm>
#include <cmath>

namespace
{
    float heightCost(const Node<GCell>* _a, const Node<GCell>* _b)
    {
        bool diagonal = _a->data->col != _b->data->col && _a->data->row != _b->data->row;
        return std::fabs(_a->data->height - _b->data->height) * 10000.f + (diagonal ? std::sqrt(2.f) : 1.f);
    }

    XMFLOAT3 cornerColor(int _corner)
    {
        const XMFLOAT3 colors[4] = {CPU_RED, CPU_MAGENTA, CPU_BLUE, CPU_GREEN};
        return colors[_corner % 4];
    }

    void cornerCell(int _corner, int _size, int& _col, int& _row)
    {
        int low = 1;
        int high = _size - 2;

        const int cols[4] = {high, low, high, low};
        const int rows[4] = {high, high, low, low};

        _col = cols[_corner % 4];
        _row = rows[_corner % 4];
    }
} // namespace

Enemy::~Enemy()
{
    delete m_stateMachine;
    delete m_agent;
}

void Enemy::CreateEnemy(const Level& _level, int _corner, GameAssets* _assets)
{
    m_cellSize = _level.cellSize();
    m_corner = _corner;
    m_mesh.CreateSphere(0.5f, 5, 5, cornerColor(_corner));

    m_entity = cpuEngine.CreateEntity();

    m_entity->pMesh = &m_mesh;

    m_alert = cpuEngine.CreateEntity();
    m_alert->pMesh = &_assets->alert;
    m_alert->visible = false;

    m_question = cpuEngine.CreateEntity();
    m_question->pMesh = &_assets->question;
    m_question->visible = false;

    m_anger = cpuEngine.CreateEntity();
    m_anger->pMesh = &_assets->anger;
    m_anger->visible = false;

    m_vision = cpuEngine.CreateEntity();
    m_vision->pMesh = &m_visionMesh;
    m_vision->pMaterial = &_assets->ringMaterial;
    m_vision->visible = false;

    m_agent = new Agent<GCell>();

    m_stateMachine = new StateMachine<Enemy>(this, StateCount);

    PatrolState* patrolState = m_stateMachine->CreateAction<PatrolState>(Patrol);
    DirectState* directState = m_stateMachine->CreateAction<DirectState>(Direct);
    InvestigateState* investigateState = m_stateMachine->CreateAction<InvestigateState>(Investigate);
    AttackState* attackState = m_stateMachine->CreateAction<AttackState>(Attack);

    patrolState->CreateTransition(Direct)->AddCondition<PlayerSpottedCondition>();
    patrolState->CreateTransition(Investigate)->AddCondition<NoiseHeardCondition>();
    directState->CreateTransition(Attack)->AddCondition<PlayerInRangeCondition>();
    directState->CreateTransition(Investigate)->AddCondition<PlayerLostCondition>();
    investigateState->CreateTransition(Direct)->AddCondition<PlayerSpottedCondition>();
    investigateState->CreateTransition(Patrol)->AddCondition<SearchDoneCondition>();
    attackState->CreateTransition(Direct)->AddCondition<PlayerInRangeCondition>(false);

    generatePatrolPath(_level);

    m_entity->transform.pos.y = 0.5f;
    if (m_agent->GetStepList().empty() == false)
    {
        m_entity->transform.pos.x = m_agent->GetStepList().front()->data->col * m_cellSize;
        m_entity->transform.pos.z = m_agent->GetStepList().front()->data->row * m_cellSize;
    }

    m_stateMachine->SetState(Patrol);
}

void Enemy::generatePatrolPath(const Level& _level)
{
    Grid<GCell>* grid = App::GetInstance().GetGrid();

    int cornerCol = 0;
    int cornerRow = 0;
    cornerCell(m_corner, grid->size, cornerCol, cornerRow);

    int home = _level.findFloorNear(cornerCol, cornerRow);

    std::vector<int> candidates;
    for (int i = 0; i < grid->size * grid->size; i++)
    {
        if (grid->map[i].data->height == 0)
            candidates.push_back(i);
    }

    auto cornerDist = [&](int _index)
    {
        int col = _index % grid->size - cornerCol;
        int row = _index / grid->size - cornerRow;
        return col * col + row * row;
    };

    std::sort(candidates.begin(), candidates.end(), [&](int _a, int _b)
              { return cornerDist(_a) < cornerDist(_b); });

    if ((int)candidates.size() > m_tuning.homeAreaSize)
        candidates.resize(m_tuning.homeAreaSize);

    for (int i = 0; i < m_tuning.patrolPointCount && candidates.empty() == false; i++)
    {
        int pick = rand() % candidates.size();
        m_agent->AddStep(&grid->map[candidates[pick]]);

        candidates[pick] = candidates.back();
        candidates.pop_back();
    }
}

Node<GCell>* Enemy::CurrentNode() const
{
    Grid<GCell>* grid = App::GetInstance().GetGrid();

    int col = (int)std::lround(m_entity->transform.pos.x / m_cellSize);
    int row = (int)std::lround(m_entity->transform.pos.z / m_cellSize);

    if (col < 0 || col >= grid->size || row < 0 || row >= grid->size)
        return nullptr;

    return &grid->map[col + row * grid->size];
}

void Enemy::sense(float _dt)
{
    Node<GCell>* player = m_context.playerNode;
    int state = m_stateMachine->GetCurrentState();
    bool hunting = state == Direct || state == Attack;

    m_playerInRange = player != nullptr && CurrentNode() == player;
    m_playerSpotted = hasLineOfSight(player, hunting ? m_tuning.loseDist : m_tuning.spotDist, hunting == false);

    if (m_playerSpotted == false)
    {
        m_lostTimer += _dt;
        return;
    }

    m_lostTimer = 0.f;
    m_lastSeenNode = player;

    if (hunting == false)
        m_alertTimer = m_tuning.alertDuration;
}

bool Enemy::hasLineOfSight(Node<GCell>* _target, int _range, bool _useCone) const
{
    Node<GCell>* self = CurrentNode();

    if (_target == nullptr || self == nullptr)
        return false;

    Grid<GCell>* grid = App::GetInstance().GetGrid();

    int distCol = _target->data->col - self->data->col;
    int distRow = _target->data->row - self->data->row;

    int distSq = distCol * distCol + distRow * distRow;

    if (distSq > _range * _range)
        return false;

    if (_useCone && distSq > m_tuning.closeDist * m_tuning.closeDist)
    {
        float facingDot = (distCol * cosf(m_facing) + distRow * sinf(m_facing)) / sqrtf((float)distSq);
        if (facingDot < cosf(XMConvertToRadians(m_tuning.fovDegrees) / 2.f))
            return false;
    }

    float floorHeight = std::max(self->data->height, _target->data->height);
    int steps = std::max(std::abs(distCol), std::abs(distRow)) * 4;

    for (int i = 1; i < steps; i++)
    {
        float t = (float)i / steps;
        int col = (int)std::lround(self->data->col + distCol * t);
        int row = (int)std::lround(self->data->row + distRow * t);

        if (grid->map[col + row * grid->size].data->height > floorHeight)
            return false;
    }

    return true;
}

void Enemy::UpdateMarks()
{
    float dt = cpuTime.delta;

    if (m_alertTimer > 0.f)
    {
        float elapsed = m_tuning.alertDuration - m_alertTimer;
        m_alertTimer -= dt;
        placeMark(m_alert, elapsed, std::clamp(m_alertTimer / m_tuning.alertFadeTime, 0.f, 1.f));
    }
    else
    {
        m_alert->visible = false;
    }

    if (m_stateMachine->GetCurrentState() == Investigate && m_alertTimer <= 0.f)
    {
        placeMark(m_question, m_questionTime, 1.f);
        m_questionTime += dt;
    }
    else
    {
        m_question->visible = false;
    }

    int state = m_stateMachine->GetCurrentState();
    bool hunting = state == Direct || state == Attack;

    if (hunting == false)
    {
        m_angerTime = 0.f;
        m_anger->visible = false;
        return;
    }

    if (m_alertTimer > 0.f)
    {
        m_anger->visible = false;
        return;
    }

    m_angerTime += dt;

    const XMFLOAT3& pos = m_entity->transform.pos;
    const XMFLOAT3& camera = cpuEngine.GetCamera()->transform.pos;

    m_anger->visible = true;
    m_anger->transform.SetScaling(m_tuning.markScale * (1.f + m_tuning.angerPulseAmount * sinf(m_angerTime * m_tuning.angerPulseSpeed)));
    m_anger->transform.SetPosition(pos.x, pos.y + m_tuning.alertHeight, pos.z);
    m_anger->transform.LookAt(camera.x, camera.y, camera.z);
}

void Enemy::UpdateVision(bool _show)
{
    Node<GCell>* self = CurrentNode();

    m_visionMesh.Clear();

    if (_show == false || self == nullptr)
    {
        m_vision->visible = false;
        return;
    }

    Grid<GCell>* grid = App::GetInstance().GetGrid();
    int state = m_stateMachine->GetCurrentState();
    bool hunting = state == Direct || state == Attack;
    int range = hunting ? m_tuning.loseDist : m_tuning.spotDist;
    int selfIndex = self->data->col + self->data->row * grid->size;

    XMFLOAT3 color = cornerColor(m_corner);
    float half = m_cellSize * m_tuning.visionTileSize / 2.f;

    for (int row = self->data->row - range; row <= self->data->row + range; row++)
    {
        for (int col = self->data->col - range; col <= self->data->col + range; col++)
        {
            if (col < 0 || col >= grid->size || row < 0 || row >= grid->size)
                continue;

            int index = col + row * grid->size;
            Node<GCell>* node = &grid->map[index];

            if (grid->CanCross(selfIndex, index) == false || hasLineOfSight(node, range, hunting == false) == false)
                continue;

            float x = col * m_cellSize;
            float z = row * m_cellSize;
            float y = node->data->top() + m_tuning.visionLift;

            XMFLOAT3 a = {x - half, y, z - half};
            XMFLOAT3 b = {x + half, y, z - half};
            XMFLOAT3 c = {x + half, y, z + half};
            XMFLOAT3 d = {x - half, y, z + half};
            m_visionMesh.AddFace(a, b, c, d, color);
        }
    }

    m_visionMesh.Optimize();
    m_vision->visible = m_visionMesh.vertices.empty() == false;
}

void Enemy::updateFacing(float _dt)
{
    float diff = std::remainder(m_facingTarget - m_facing, XM_2PI);
    float step = m_tuning.turnSpeed * _dt;

    m_facing += std::clamp(diff, -step, step);
    m_entity->transform.LookTo(cosf(m_facing), 0.f, sinf(m_facing));
}

void Enemy::placeMark(cpu_entity* _mark, float _elapsed, float _fade)
{
    float t = std::min(_elapsed / m_tuning.alertPopTime, 1.f) - 1.f;
    float scale = 1.f + 2.70158f * t * t * t + 1.70158f * t * t;
    scale = std::max(scale * _fade, 0.01f) * m_tuning.markScale;

    const XMFLOAT3& pos = m_entity->transform.pos;
    const XMFLOAT3& camera = cpuEngine.GetCamera()->transform.pos;

    _mark->visible = true;
    _mark->transform.SetScaling(scale);
    _mark->transform.SetPosition(pos.x, pos.y + m_tuning.alertHeight, pos.z);
    _mark->transform.LookAt(camera.x, camera.y, camera.z);
}

void Enemy::HearNoise(Node<GCell>* _source)
{
    Node<GCell>* self = CurrentNode();
    int state = m_stateMachine->GetCurrentState();

    if (_source == nullptr || self == nullptr || state == Direct || state == Attack)
        return;

    int distCol = _source->data->col - self->data->col;
    int distRow = _source->data->row - self->data->row;

    if (distCol * distCol + distRow * distRow > m_tuning.hearDist * m_tuning.hearDist)
        return;

    m_lastSeenNode = _source;

    if (state == Investigate)
        StartInvestigate();
    else
        m_noiseHeard = true;
}

void Enemy::Update(const EnemyContext& _context)
{
    m_context = _context;
    sense(cpuTime.delta);
    m_stateMachine->Update();
    updateFacing(cpuTime.delta);
}

void Enemy::StartPatrol()
{
    m_chaseNode = nullptr;
    m_agent->SetTarget(nullptr);
    m_agent->SetPatrol(true);

    Node<GCell>* self = CurrentNode();
    if (self == nullptr || m_agent->GetStepList().empty())
        return;

    Grid<GCell>* grid = App::GetInstance().GetGrid();
    m_agent->RecalculPath(self, m_agent->GetStepList().back(), heightCost, grid, grid->size, false);
}

void Enemy::FollowPatrol()
{
    if (m_agent->GetPathList().empty())
    {
        Node<GCell>* self = CurrentNode();
        if (self == nullptr || m_agent->GetStepList().empty())
            return;

        Grid<GCell>* grid = App::GetInstance().GetGrid();
        m_agent->InvertStepList();
        m_agent->RecalculPath(self, m_agent->GetStepList().back(), heightCost, grid, grid->size, false);
    }

    MoveAlongPath();
}

void Enemy::StartChase()
{
    m_chaseNode = nullptr;
    m_noiseHeard = false;
    m_agent->SetPatrol(false);
}

void Enemy::Chase()
{
    Node<GCell>* target = m_context.playerNode;

    if (target == nullptr)
        return;

    if (target != m_chaseNode)
    {
        Node<GCell>* self = CurrentNode();
        if (self == nullptr)
            return;

        Grid<GCell>* grid = App::GetInstance().GetGrid();
        m_chaseNode = target;
        m_agent->SetTarget(m_chaseNode);
        m_agent->RecalculPath(self, m_chaseNode, heightCost, grid, grid->size, false);
    }

    MoveAlongPath();
}

void Enemy::StartInvestigate()
{
    m_chaseNode = nullptr;
    m_searchNode = nullptr;
    m_searchTimer = 0.f;
    m_searchDone = false;
    m_noiseHeard = false;
    m_questionTime = 0.f;
    m_lookStep = -1;
    m_searchPoints.clear();
    m_agent->SetPatrol(false);

    if (m_lastSeenNode == nullptr)
        return;

    Grid<GCell>* grid = App::GetInstance().GetGrid();
    int centerCol = m_lastSeenNode->data->col;
    int centerRow = m_lastSeenNode->data->row;
    int center = centerCol + centerRow * grid->size;

    m_searchPoints.push_back(m_lastSeenNode);

    std::vector<bool> reached = grid->floodFill(center);

    std::vector<int> candidates;
    for (int row = centerRow - m_tuning.searchRadius; row <= centerRow + m_tuning.searchRadius; row++)
    {
        for (int col = centerCol - m_tuning.searchRadius; col <= centerCol + m_tuning.searchRadius; col++)
        {
            if (col < 0 || col >= grid->size || row < 0 || row >= grid->size)
                continue;

            int index = col + row * grid->size;
            if (index != center && reached[index])
                candidates.push_back(index);
        }
    }

    for (int i = 0; i < m_tuning.searchPointCount && candidates.empty() == false; i++)
    {
        int pick = rand() % candidates.size();
        m_searchPoints.push_back(&grid->map[candidates[pick]]);

        candidates[pick] = candidates.back();
        candidates.pop_back();
    }
}

void Enemy::InvestigateArea()
{
    if (m_searchPoints.empty())
    {
        m_searchDone = true;
        return;
    }

    Node<GCell>* target = m_searchPoints.front();

    if (target != m_searchNode)
    {
        Node<GCell>* self = CurrentNode();
        if (self == nullptr)
            return;

        Grid<GCell>* grid = App::GetInstance().GetGrid();
        m_searchNode = target;
        m_agent->SetTarget(m_searchNode);
        m_agent->RecalculPath(self, m_searchNode, heightCost, grid, grid->size, false);
    }

    if (m_agent->GetPathList().empty())
    {
        const float lookOffsets[] = {-XM_PIDIV2, 0.f, XM_PIDIV2};
        const int lookCount = 3;

        if (m_lookStep < 0)
        {
            m_lookStep = 0;
            m_lookBase = m_facingTarget;
            m_searchTimer = 0.f;
        }

        m_facingTarget = m_lookBase + lookOffsets[m_lookStep];

        m_searchTimer += cpuTime.delta;
        if (m_searchTimer >= m_tuning.lookDuration)
        {
            m_searchTimer = 0.f;
            m_lookStep++;

            if (m_lookStep >= lookCount)
            {
                m_lookStep = -1;
                m_facingTarget = m_lookBase;
                m_searchPoints.pop_front();
            }
        }
        return;
    }

    MoveAlongPath();
}

void Enemy::MoveAlongPath()
{
    if (m_agent->GetPathList().empty())
        return;

    float dt = cpuTime.delta;

    V2 cell = m_agent->GetPathList().front();
    float targetX = cell.x * m_cellSize;
    float targetZ = cell.y * m_cellSize;

    float dirX = targetX - m_entity->transform.pos.x;
    float dirZ = targetZ - m_entity->transform.pos.z;

    float dist = std::sqrt(dirX * dirX + dirZ * dirZ);
    float step = m_tuning.speed * dt;

    if (dist <= step)
    {
        m_entity->transform.pos.x = targetX;
        m_entity->transform.pos.z = targetZ;
        m_agent->PopFront();
        return;
    }

    m_facingTarget = atan2f(dirZ, dirX);

    m_entity->transform.pos.x += dirX / dist * step;
    m_entity->transform.pos.z += dirZ / dist * step;
}
