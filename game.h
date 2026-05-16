#pragma once
#include <vector>

class Renderer;
class Sprite;
class Scene;
class InputSystem;

class Game {
public:
	static Game& GetInstance();
	static void DestroyInstance();

	void NextScene();
	bool Initialise();
	bool DoGameLoop();
	void Quit();

	void ToggleDebugWindow();

protected:
	void Process(float deltaTime);
	void Draw(Renderer& renderer);

	void ProcessFrameCounting(float deltaTime);
	void DebugDraw();

private:
	Game();
	~Game();
	Game(const Game& game);
	Game& operator=(const Game& game);

public:

protected:
	static Game* sm_pInstance;

	std::vector<Scene*> m_scene;
	int m_iCurrentScene;
	Renderer* m_pRenderer;

	bool m_bShowDebugWindow;
	InputSystem* m_pInputSystem;
	

	__int64 m_iLastTime;
	float m_fExecutionTime;
	float m_fElapsedSeconds;
	int m_iFrameCount;
	int m_iFPS;

#ifdef USE_LAG
	float m_flag;
	int m_iUpdateCount;
#endif 

	bool m_bLooping;

private:


};

