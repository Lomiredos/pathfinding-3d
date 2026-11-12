#pragma once

#include <pf-grid/AgentManager.h>
#include "StateMachine.h"
#include "GCell.h"

struct cpu_entity;
struct cpu_mesh;
struct GameAssets;
class Level;

struct EnemyContext
{
    Node<GCell>* playerNode = nullptr;
};

class Enemy
{
public:
    enum State
    {
        Patrol,
        Direct,
        Investigate,
        Attack,
        StateCount
    };

private:
    struct Tuning
    {
        float speed = 4.5f;
        int spotDist = 3;
        int loseDist = 5;
        float loseDelay = 0.6f;
        int searchRadius = 2;
        int searchPointCount = 2;
        float lookDuration = 0.5f;
        float fovDegrees = 140.f;
        int closeDist = 1;
        float turnSpeed = 10.f;
        float angerPulseSpeed = 9.f;
        float angerPulseAmount = 0.25f;
        int hearDist = 8;
        int patrolPointCount = 4;
        int homeAreaSize = 45;
        float alertDuration = 1.2f;
        float alertPopTime = 0.25f;
        float alertFadeTime = 0.15f;
        float alertHeight = 0.7f;
        float markScale = 1.6f;
        float visionTileSize = 0.8f;
        float visionLift = 0.03f;
    };

    Tuning m_tuning;
    int m_corner = 0;

    float m_cellSize = 1.f;

    cpu_mesh m_mesh;
    cpu_entity* m_entity = nullptr;
    cpu_entity* m_alert = nullptr;
    cpu_entity* m_question = nullptr;
    cpu_entity* m_anger = nullptr;
    cpu_mesh m_visionMesh;
    cpu_entity* m_vision = nullptr;
    float m_alertTimer = 0.f;
    float m_questionTime = 0.f;
    float m_angerTime = 0.f;
    float m_facing = 0.f;
    float m_facingTarget = 0.f;
    float m_lookBase = 0.f;
    int m_lookStep = -1;

    AgentManager<GCell>* m_agents = nullptr;
    Grid<GCell>* m_grid = nullptr;
    int m_agentId = -1;
    std::vector<int> m_patrolRoute;
    StateMachine<Enemy>* m_stateMachine = nullptr;

    EnemyContext m_context;
    Node<GCell>* m_chaseNode = nullptr;
    Node<GCell>* m_lastSeenNode = nullptr;
    Node<GCell>* m_searchNode = nullptr;
    std::deque<Node<GCell>*> m_searchPoints;
    float m_searchTimer = 0.f;
    float m_lostTimer = 0.f;
    bool m_playerSpotted = false;
    bool m_searchDone = false;
    bool m_noiseHeard = false;
    bool m_playerInRange = false;

    void generatePatrolPath(const Level& _level);
    void restartPatrol();
    int indexOf(const Node<GCell>* _node) const;
    void sense(float _dt);
    bool hasLineOfSight(Node<GCell>* _target, int _range, bool _useCone) const;
    void updateFacing(float _dt);
    void placeMark(cpu_entity* _mark, float _elapsed, float _fade);

public:
    Enemy() = default;
    ~Enemy();

    Enemy(const Enemy&) = delete;
    Enemy& operator=(const Enemy&) = delete;

    void CreateEnemy(const Level& _level, int _corner, GameAssets* _assets, AgentManager<GCell>* _agents);
    void Update(const EnemyContext& _context);
    void UpdateMarks();
    void UpdateVision(bool _show);
    void HearNoise(Node<GCell>* _source);

    void StartPatrol();
    void FollowPatrol();
    void StartChase();
    void Chase();
    void StartInvestigate();
    void InvestigateArea();
    void SyncFromAgent();

    bool IsPlayerSpotted() const { return m_playerSpotted; }
    bool IsPlayerLost() const { return m_lostTimer >= m_tuning.loseDelay; }
    bool IsSearchDone() const { return m_searchDone; }
    bool IsNoiseHeard() const { return m_noiseHeard; }
    bool IsPlayerInRange() const { return m_playerInRange; }

    Node<GCell>* CurrentNode() const;
    int GetState() const { return m_stateMachine->GetCurrentState(); }
    cpu_entity* GetEntity() { return m_entity; }
    cpu_entity* GetAlertEntity() { return m_alert; }
    cpu_entity* GetQuestionEntity() { return m_question; }
    cpu_entity* GetAngerEntity() { return m_anger; }
    cpu_entity* GetVisionEntity() { return m_vision; }
};
