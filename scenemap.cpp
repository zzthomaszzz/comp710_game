#include "scenemap.h"
#include "./lib/imgui/imgui.h"
#include "renderer.h"
#include "sprite.h"
#include "player.h"
#include "guard.h"
#include "node.h"
#include "inputsystem.h"
#include "game.h"
#include "logmanager.h"

SceneMap::SceneMap() 
	:m_mapGrid{}
	, m_pGuard_1{}
	, m_pGuard_2{}
	, m_pGuard_3{}
	, m_pPlayer{}
	, m_bWon {false}
	, m_bGameOver{false}
	, m_currentLevel{1}
	, m_pRenderer{}
{

}

SceneMap::~SceneMap() {
	delete m_pPlayer;
	m_pPlayer = 0;
	delete m_pGuard_1;
	m_pGuard_1 = 0;
	delete m_pGuard_2;
	m_pGuard_2 = 0;
	delete m_pGuard_3;
	m_pGuard_3 = 0;
}

//Path = 0,
//Wall = 1,
//PlayerSpawn = 2,
//Guard_1 = 3,
//Guard_2 = 4,
//Guard_3 = 5,
//Treasure = 6,

bool SceneMap::Initialise(Renderer& renderer) {
	m_pRenderer = &renderer;
	m_pPlayer = new Player();
	int mapData[10][13];
	if (m_currentLevel == 1) {
		int level_1[10][13] = {
		{2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{0, 0, 1, 0, 1, 1, 1, 0, 1, 0, 0, 0, 1},
		{0, 0, 0, 0, 0, 0, 1, 0, 1, 3, 1, 1, 1},
		{0, 0, 0, 0, 1, 0, 4, 0, 0, 0, 4, 0, 1},
		{0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 1, 0, 1},
		{0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 1},
		{0, 0, 5, 0, 1, 0, 0, 0, 6, 0, 0, 0, 1},
		{0, 0, 1, 0, 0, 5, 0, 0, 0, 0, 0, 0, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
		};
		memcpy(mapData, level_1, sizeof(mapData));
	}
	else if (m_currentLevel == 2) {
		int level_2[10][13] = {
		{4, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 6, 1},
		{0, 1, 0, 0, 2, 1, 0, 1, 1, 0, 1, 0, 1},
		{0, 1, 0, 1, 1, 1, 0, 1, 0, 0, 1, 0, 1},
		{0, 0, 0, 0, 0, 0, 0, 1, 3, 3, 0, 0, 1},
		{0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1},
		{0, 1, 1, 0, 1, 0, 1, 0, 1, 1, 0, 0, 1},
		{0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 1},
		{0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 1, 1},
		{0, 0, 1, 0, 4, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
		};
		memcpy(mapData, level_2, sizeof(mapData));
	}
	else if (m_currentLevel == 3) {
		int level_3[10][13] = {
		{0, 6, 1, 0, 0, 0, 3, 0, 0, 0, 1, 0, 1},
		{0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1},
		{0, 4, 0, 0, 4, 1, 1, 1, 0, 0, 1, 0, 1},
		{1, 1, 0, 1, 0, 1, 2, 1, 0, 0, 0, 3, 1},
		{0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 1, 0, 1},
		{0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 0, 1},
		{5, 0, 0, 0, 5, 0, 0, 0, 0, 1, 0, 1, 1},
		{0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1, 1},
		{0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
		};
		memcpy(mapData, level_3, sizeof(mapData));
	}
	
	for (int y = 0; y < 10; y++)
	{
		for (int x = 0; x < 13; x++)
		{
			int posX = (x * tileSize) + (tileSize / 2);
			int posY = (y * tileSize) + (tileSize / 2);
			if ((TileType)mapData[y][x] == PlayerSpawn) {
				m_pPlayer->setSpawn(posX, posY);
			}
			m_mapGrid[y][x].initialise(posX, posY, x, y, (TileType)mapData[y][x], renderer);
		}
	}

	TileType guardTypes[3] = { Guard_1, Guard_2, Guard_3 };
	int guard_count = 0;

	for (int g = 0; g < 3; g++)
	{
		int found = 0;
		int spawnPixelX = 0, spawnPixelY = 0;
		int patrolPixelX = 0, patrolPixelY = 0;

		for (int y = 0; y < 10; y++)
		{
			for (int x = 0; x < 13; x++)
			{
				if (m_mapGrid[y][x].getTileType() == guardTypes[g])
				{
					int pixelX = x * tileSize + tileSize / 2;
					int pixelY = y * tileSize + tileSize / 2;

					if (found == 0)
					{
						spawnPixelX = pixelX;
						spawnPixelY = pixelY;
					}
					else if (found == 1)
					{
						patrolPixelX = pixelX;
						patrolPixelY = pixelY;
					}

					m_mapGrid[y][x].setTileType(Path);
					found++;
				}
			}
		}

		if (found == 2)
		{
			std::vector<Vector2> patrol;
			patrol.push_back(Vector2(spawnPixelX, spawnPixelY));
			patrol.push_back(Vector2(patrolPixelX, patrolPixelY));

			if (guard_count == 0) {
				m_pGuard_1 = new Guard();
				m_pGuard_1->setGrid(m_mapGrid);
				m_pGuard_1->SetPlayer(m_pPlayer);
				m_pGuard_1->SetPatrolPath(patrol);
				m_pGuard_1->Initialise(renderer);
				m_pGuard_1->setSpawn(spawnPixelX, spawnPixelY);
				guard_count++;
			}
			else if (guard_count == 1) {
				m_pGuard_2 = new Guard();
				m_pGuard_2->setGrid(m_mapGrid);
				m_pGuard_2->SetPlayer(m_pPlayer);
				m_pGuard_2->SetPatrolPath(patrol);
				m_pGuard_2->Initialise(renderer);
				m_pGuard_2->setSpawn(spawnPixelX, spawnPixelY);
				guard_count++;
			}
			else if (guard_count == 2) {
				m_pGuard_3 = new Guard();
				m_pGuard_3->setGrid(m_mapGrid);
				m_pGuard_3->SetPlayer(m_pPlayer);
				m_pGuard_3->SetPatrolPath(patrol);
				m_pGuard_3->Initialise(renderer);
				m_pGuard_3->setSpawn(spawnPixelX, spawnPixelY);
			}
		}
	}
	
	m_pPlayer->setGrid(m_mapGrid);
	m_pPlayer->Initialise(renderer);

	return true;
}


void SceneMap::Process(float deltaTime, InputSystem& inputSystem)
{
	if (inputSystem.GetKeyState(SDL_SCANCODE_ESCAPE) == BS_PRESSED)
	{
		Game::GetInstance().Quit();
		return;
	}
	if (m_bWon || m_bGameOver)
	{
		ButtonState rKey = inputSystem.GetKeyState(SDL_SCANCODE_R);
		if (rKey == BS_PRESSED)
		{
			if (m_bWon)
			{
				m_currentLevel++;

				if (m_currentLevel > 3)
					m_currentLevel = 1;
			}
			delete m_pPlayer;   m_pPlayer = nullptr;
			delete m_pGuard_1;  m_pGuard_1 = nullptr;
			delete m_pGuard_2;  m_pGuard_2 = nullptr;
			delete m_pGuard_3;  m_pGuard_3 = nullptr;
			m_bWon = false;
			m_bGameOver = false;
			Initialise(*m_pRenderer);
		}
		return;
	}
	m_pPlayer->Process(deltaTime, inputSystem);
	if (m_pGuard_1) {
		m_pGuard_1->Process(deltaTime, inputSystem);
	}
	if (m_pGuard_2) {
		m_pGuard_2->Process(deltaTime, inputSystem);
	}
	if (m_pGuard_3) {
		m_pGuard_3->Process(deltaTime, inputSystem);
	}

	if (!m_pPlayer->IsAlive())
	{
		m_bGameOver = true;
		LogManager::GetInstance().Log("Player caught - game over");
	}

	int playerCol = (int)(m_pPlayer->getX() / tileSize);
	int playerRow = (int)(m_pPlayer->getY() / tileSize);
	if (playerCol >= 0 && playerCol < 13 && playerRow >= 0 && playerRow < 10)
	{
		TileType currentTile = m_mapGrid[playerRow][playerCol].getTileType();

		if (currentTile == Treasure && !m_pPlayer->HasTreasure())
		{
			m_pPlayer->PickUpTreasure();
			LogManager::GetInstance().Log("Player picked up treasure");
			m_mapGrid[playerRow][playerCol].setTileType(Path);
		}
		if (currentTile == PlayerSpawn && m_pPlayer->HasTreasure())
		{
			m_bWon = true;
			LogManager::GetInstance().Log("Player won level");
		}
	}

	

}

void SceneMap::Draw(Renderer& renderer)
{
	for (int y = 0; y < 10; y++)
	{
		for (int x = 0; x < 13; x++)
		{
			m_mapGrid[y][x].Draw(renderer);
		}
	}
	if (m_pPlayer && m_pPlayer->IsAlive()) {
		m_pPlayer->Draw(renderer);
	}
	if (m_pGuard_1) {
		m_pGuard_1->Draw(renderer);
	}
	if (m_pGuard_2) {
		m_pGuard_2->Draw(renderer);
	}
	if (m_pGuard_3) {
		m_pGuard_3->Draw(renderer);
	}

	ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Always);
	ImGui::SetNextWindowBgAlpha(0.6f);
	ImGui::Begin("##hud", nullptr,
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_AlwaysAutoResize);

	ImGui::Text("Level: %d", m_currentLevel);
	ImGui::Separator();

	if (m_bWon)
	{
		ImGui::Text("YOU WIN!  Press R for next level.");
	}
	else if (m_bGameOver)
	{
		ImGui::Text("GAME OVER!  Press R to retry.");
	}
	else
	{
		if (m_pPlayer && m_pPlayer->HasTreasure())
			ImGui::Text("Treasure collected! Return to spawn!");
		else
			ImGui::Text("Find the treasure and return to spawn!");

		ImGui::Separator();
		ImGui::Text("Arrow Keys - Move");
		ImGui::Text("Avoid the guards!");
	}

	ImGui::End();
}

void SceneMap::DebugDraw()
{
	ImGui::Text("Level: %d", m_currentLevel);

	if (m_bWon)
		ImGui::Text("YOU WIN! Press R for next level.");
	else if (m_bGameOver)
		ImGui::Text("GAME OVER! Press R to retry.");
	else if (m_pPlayer && m_pPlayer->HasTreasure())
		ImGui::Text("Treasure collected! Return to spawn!");
	else
		ImGui::Text("Find the treasure and return to spawn!");

	ImGui::Separator();
	ImGui::Text("Arrow Keys - Move");
	ImGui::Text("Avoid the guards!");
}