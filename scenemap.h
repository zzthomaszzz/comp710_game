#pragma once

#include "scene.h"
#include "node.h"



class Renderer;
class Sprite;
class Player;
class Guard;

int const tileSize = 64;

class SceneMap : public Scene
{
public:
	SceneMap();
	virtual ~SceneMap();

	virtual bool Initialise(Renderer& renderer);
	virtual void Process(float deltaTime, InputSystem& inputSystem);
	virtual void Draw(Renderer& renderer);
	virtual void DebugDraw();

protected:
	
private:
	SceneMap(const SceneMap& sceneSplashAut);
	SceneMap& operator=(const SceneMap& sceneSplashAut);

public:

protected:
	int m_currentLevel;
	Player* m_pPlayer;
	Guard* m_pGuard_1;
	Guard* m_pGuard_2;
	Guard* m_pGuard_3;
	Node m_mapGrid[10][13];
	bool m_bWon;
	bool m_bGameOver;
	Renderer* m_pRenderer;


private:

};