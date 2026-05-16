#pragma once
#include "entity.h"
#include "pathfinder.h"
#include "vector2.h"

#include "player.h"

class Renderer;
class InputSystem;
class Pathfinder;

enum class GuardState
{
    Patrol,
    Chase,
    Search,
    ReturnToPatrol
};

class Guard : public Entity
{
public:
    Guard();
    virtual ~Guard();

    virtual bool Initialise(Renderer& rendere);
    virtual void Process(float deltaTime, InputSystem& inputSystem);
    virtual void Draw(Renderer& renderer);

    void SetPlayer(Player* pPlayer);
    void SetPatrolPath(std::vector<Vector2> waypoints);

private:
    bool CanSeePlayer() const;
    bool HasLineOfSight(float fromX, float fromY, float toX, float toY) const;
    float GetDistanceToPlayer() const;
    void MoveToward(Vector2 target, float deltaTime);
    bool NearTarget(Vector2 target) const;
    void RequestPath(int goalGX, int goalGY);

    Player* m_pPlayer;
    Pathfinder m_pathfinder;
    GuardState m_state;

    std::vector<Vector2> m_patrolWaypoints;
    int m_patrolIndex;

    std::vector<Vector2> m_currentPath;
    int m_pathIndex;

    float m_rePathTimer;
    float m_searchWaitTimer;
    Vector2 m_lastKnownPlayerPos;

    static const int GUARD_SPEED = 100;
    static const int GUARD_TILE_SIZE = 64;
    static constexpr float REPATH_INTERVAL = 1.0f;
    static constexpr float SEARCH_WAIT = 3.0f;
    static constexpr float CONTACT_DIST = 32.0f;
    static constexpr float REACH_DIST = 8.0f;
};