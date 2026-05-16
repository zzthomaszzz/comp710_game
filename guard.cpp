
#include "guard.h"
#include "player.h"
#include "inputsystem.h"
#include "pathfinder.h"
#include "node.h"
#include "sprite.h"
#include "renderer.h"
#include <cmath>
#include "logmanager.h"

Guard::Guard()
	: m_pPlayer{ 0 }
	, m_pathfinder{}
	, m_state{ GuardState::Patrol }
	, m_patrolWaypoints{}
	, m_patrolIndex{ 0 }
	, m_currentPath{}
	, m_pathIndex{ 0 }
	, m_rePathTimer{ 0.0f }
	, m_searchWaitTimer{ 0.0f }
	, m_lastKnownPlayerPos{}
{

}

Guard::~Guard()
{
	delete m_pSprite;
	m_pSprite = 0;
	m_pPlayer = 0;
}

bool Guard::Initialise(Renderer& renderer)
{
	m_pSprite = renderer.CreateSprite("../assets/entity_sample.png");
	m_speed = GUARD_SPEED;
	m_vision = 3;
	m_state = GuardState::Patrol;
	m_patrolIndex = 0;
	m_pathIndex = 0;
	m_rePathTimer = 0.0f;
	m_searchWaitTimer = 0.0f;
	return true;
}

void Guard::Draw(Renderer& renderer)
{
	if (m_pSprite)
	{
		m_pSprite->Draw(renderer);
	}
}

void Guard::SetPlayer(Player* pPlayer)
{
	m_pPlayer = pPlayer;
}

void Guard::SetPatrolPath(std::vector<Vector2> waypoints)
{
	m_patrolWaypoints = waypoints;
}

void Guard::MoveToward(Vector2 target, float deltaTime)
{
	Vector2 dir(target.x - m_posX, target.y - m_posY);
	if (dir.Length() > 0.0f)
	{
		dir.Normalise();
		m_posX += dir.x * GUARD_SPEED * deltaTime;
		m_posY += dir.y * GUARD_SPEED * deltaTime;
		syncPos();
	}
}

bool Guard::NearTarget(Vector2 target) const
{
	float dx = target.x - m_posX;
	float dy = target.y - m_posY;
	float dist = sqrt(dx * dx + dy * dy);
	return dist < REACH_DIST;
}

void Guard::RequestPath(int goalGX, int goalGY)
{
	int myGX = (int)(m_posX / GUARD_TILE_SIZE);
	int myGY = (int)(m_posY / GUARD_TILE_SIZE);
	m_currentPath = m_pathfinder.FindPath(m_pGrid, myGX, myGY, goalGX, goalGY);
	m_pathIndex = 0;
}

void Guard::Process(float deltaTime, InputSystem& inputSystem)
{
	if (m_state == GuardState::Patrol)
	{
		if (!m_patrolWaypoints.empty())
		{
			// request path if none exists yet
			if (m_currentPath.empty() || m_pathIndex >= (int)m_currentPath.size())
			{
				int pgx = (int)(m_patrolWaypoints[m_patrolIndex].x / GUARD_TILE_SIZE);
				int pgy = (int)(m_patrolWaypoints[m_patrolIndex].y / GUARD_TILE_SIZE);
				RequestPath(pgx, pgy);
			}

			if (m_pathIndex < (int)m_currentPath.size())
			{
				MoveToward(m_currentPath[m_pathIndex], deltaTime);
				if (NearTarget(m_currentPath[m_pathIndex]))
				{
					m_pathIndex++;
				}
			}
			else
			{
				m_patrolIndex = (m_patrolIndex + 1) % (int)m_patrolWaypoints.size();
				int pgx = (int)(m_patrolWaypoints[m_patrolIndex].x / GUARD_TILE_SIZE);
				int pgy = (int)(m_patrolWaypoints[m_patrolIndex].y / GUARD_TILE_SIZE);
				RequestPath(pgx, pgy);
			}
		}

		if (CanSeePlayer())
		{
			LogManager::GetInstance().Log("Guard: Patrol -> Chase");
			int pgx = (int)(m_pPlayer->getX() / GUARD_TILE_SIZE);
			int pgy = (int)(m_pPlayer->getY() / GUARD_TILE_SIZE);
			RequestPath(pgx, pgy);
			m_rePathTimer = REPATH_INTERVAL;
			m_state = GuardState::Chase;
		}

		if (GetDistanceToPlayer() < CONTACT_DIST)
		{
			m_pPlayer->Kill();
		}
	}
	else if (m_state == GuardState::Chase)
	{
		if (GetDistanceToPlayer() < CONTACT_DIST)
		{
			m_pPlayer->Kill();
		}

		if (!CanSeePlayer())
		{
			LogManager::GetInstance().Log("Guard: Chase -> Search");
			m_lastKnownPlayerPos.Set(m_pPlayer->getX(), m_pPlayer->getY());
			int lgx = (int)(m_lastKnownPlayerPos.x / GUARD_TILE_SIZE);
			int lgy = (int)(m_lastKnownPlayerPos.y / GUARD_TILE_SIZE);
			RequestPath(lgx, lgy);
			m_searchWaitTimer = SEARCH_WAIT;
			m_state = GuardState::Search;
		}
		else
		{
			m_rePathTimer -= deltaTime;
			if (m_rePathTimer <= 0.0f || m_pathIndex >= (int)m_currentPath.size())
			{
				int pgx = (int)(m_pPlayer->getX() / GUARD_TILE_SIZE);
				int pgy = (int)(m_pPlayer->getY() / GUARD_TILE_SIZE);
				RequestPath(pgx, pgy);
				m_rePathTimer = REPATH_INTERVAL;
			}

			if (m_pathIndex < (int)m_currentPath.size())
			{
				MoveToward(m_currentPath[m_pathIndex], deltaTime);
				if (NearTarget(m_currentPath[m_pathIndex]))
				{
					m_pathIndex++;
				}
			}
		}
	}
	else if (m_state == GuardState::Search)
	{
		if (CanSeePlayer())
		{
			int pgx = (int)(m_pPlayer->getX() / GUARD_TILE_SIZE);
			int pgy = (int)(m_pPlayer->getY() / GUARD_TILE_SIZE);
			RequestPath(pgx, pgy);
			m_rePathTimer = REPATH_INTERVAL;
			m_state = GuardState::Chase;
		}
		else if (m_pathIndex < (int)m_currentPath.size())
		{
			MoveToward(m_currentPath[m_pathIndex], deltaTime);
			if (NearTarget(m_currentPath[m_pathIndex]))
			{
				m_pathIndex++;
			}
		}
		else
		{
			m_searchWaitTimer -= deltaTime;
			if (m_searchWaitTimer <= 0.0f)
			{
				if (!m_patrolWaypoints.empty())
				{
					int pgx = (int)(m_patrolWaypoints[m_patrolIndex].x / GUARD_TILE_SIZE);
					int pgy = (int)(m_patrolWaypoints[m_patrolIndex].y / GUARD_TILE_SIZE);
					RequestPath(pgx, pgy);
				}
				LogManager::GetInstance().Log("Guard: Search -> ReturnToPatrol");
				m_state = GuardState::ReturnToPatrol;
			}
		}
	}
	else if (m_state == GuardState::ReturnToPatrol)
	{
		if (CanSeePlayer())
		{
			int pgx = (int)(m_pPlayer->getX() / GUARD_TILE_SIZE);
			int pgy = (int)(m_pPlayer->getY() / GUARD_TILE_SIZE);
			RequestPath(pgx, pgy);
			m_rePathTimer = REPATH_INTERVAL;
			m_state = GuardState::Chase;
		}
		else if (m_pathIndex < (int)m_currentPath.size())
		{
			MoveToward(m_currentPath[m_pathIndex], deltaTime);
			if (NearTarget(m_currentPath[m_pathIndex]))
			{
				m_pathIndex++;
			}
		}
		else
		{
			LogManager::GetInstance().Log("Guard: ReturnToPatrol -> Patrol");
			m_currentPath.clear();
			m_state = GuardState::Patrol;
		}
	}
}

bool Guard::CanSeePlayer() const
{
	if (GetDistanceToPlayer() <= m_vision * GUARD_TILE_SIZE)
	{
		if (HasLineOfSight(m_posX, m_posY, m_pPlayer->getX(), m_pPlayer->getY()))
		{
			return true;
		}
	}
	return false;
}

float Guard::GetDistanceToPlayer() const
{
	float dx = m_posX - m_pPlayer->getX();
	float dy = m_posY - m_pPlayer->getY();
	return sqrt(dx * dx + dy * dy);
}

bool Guard::HasLineOfSight(float fromX, float fromY, float toX, float toY) const
{
	float dx = toX - fromX;
	float dy = toY - fromY;
	float distance = sqrt(dx * dx + dy * dy);

	if (distance == 0) return true;

	int steps = (int)(distance / 32.0f);
	if (steps == 0) return true;

	float stepX = dx / steps;
	float stepY = dy / steps;

	for (int i = 1; i <= steps; i++)
	{
		float sampleX = fromX + (stepX * i);
		float sampleY = fromY + (stepY * i);

		int col = (int)(sampleX / GUARD_TILE_SIZE);
		int row = (int)(sampleY / GUARD_TILE_SIZE);

		if (col < 0 || col >= 13 || row < 0 || row >= 10)
			return false;

		if (!m_pGrid[row][col].isWalkable())
			return false;
	}

	return true;
}
