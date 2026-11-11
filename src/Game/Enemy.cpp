#include "pch.h"
#include "Enemy.h"
#include "AgentStates.h"
#include "Level.h"

#include <algorithm>
#include <cmath>

namespace
{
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
}

void Enemy::CreateEnemy(const Level& _level, int _corner, GameAssets* _assets, AgentManager<GCell>* _agents)
{
    m_agents = _agents;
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

    for (int cell : m_patrolRoute)
    {
        m_agentId = m_agents->spawn(cell);
        if (m_agentId != -1)
            break;
    }

    m_entity->transform.pos.y = 0.5f;
    if (m_agentId != -1)
    {
        m_agents->setSpeed(m_agentId, m_tuning.speed / m_cellSize);
        SyncFromAgent();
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
        m_patrolRoute.push_back(candidates[pick]);

        candidates[pick] = candidates.back();
        candidates.pop_back();
    }
}

Node<GCell>* Enemy::CurrentNode() const
{
    if (m_agentId == -1)
        return nullptr;

    return &App::GetInstance().GetGrid()->map[m_agents->agent(m_agentId).cell];
}

int Enemy::indexOf(const Node<GCell>* _node) const
{
    return _node->data->col + _node->data->row * App::GetInstance().GetGrid()->size;
}

void Enemy::SyncFromAgent()
{
    if (m_agentId == -1)
        return;

    const GridAgent& agent = m_agents->agent(m_agentId);
    int size = App::GetInstance().GetGrid()->size;

    float col, row;
    agent.position(size, col, row);
    m_entity->transform.pos.x = col * m_cellSize;
    m_entity->transform.pos.z = row * m_cellSize;

    if (agent.next == -1)
        return;

    int dirCol = agent.next % size - agent.cell % size;
    int dirRow = agent.next / size - agent.cell / size;
    m_facingTarget = atan2f((float)dirRow, (float)dirCol);
}

void Enemy::restartPatrol()
{
    if (m_agentId == -1)
        return;
    m_agents->setRoute(m_agentId, m_patrolRoute, true);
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

            if (hasLineOfSight(node, range, hunting == false) == false)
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
    restartPatrol();
}

void Enemy::FollowPatrol()
{
    if (m_agentId != -1 && m_agents->agent(m_agentId).state == GridAgent::State::Idle)
        restartPatrol();
}

void Enemy::StartChase()
{
    m_chaseNode = nullptr;
    m_noiseHeard = false;
    if (m_agentId != -1)
        m_agents->setPatrol(m_agentId, false);
}

void Enemy::Chase()
{
    Node<GCell>* target = m_context.playerNode;

    if (target == nullptr || m_agentId == -1)
        return;
    if (target == m_chaseNode && m_agents->agent(m_agentId).state != GridAgent::State::Idle)
        return;

    m_chaseNode = target;
    if (m_agents->setDestination(m_agentId, indexOf(target)) == false)
        m_agents->halt(m_agentId);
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
    if (m_agentId != -1)
        m_agents->setPatrol(m_agentId, false);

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
    if (m_searchPoints.empty() || m_agentId == -1)
    {
        m_searchDone = true;
        return;
    }

    Node<GCell>* target = m_searchPoints.front();

    if (target != m_searchNode)
    {
        m_searchNode = target;
        if (m_agents->setDestination(m_agentId, indexOf(target)) == false)
        {
            m_searchPoints.pop_front();
            m_searchNode = nullptr;
            return;
        }
    }

    if (m_agents->agent(m_agentId).state == GridAgent::State::Idle)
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

}
