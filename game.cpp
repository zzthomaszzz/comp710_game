#include "game.h"
#include "logmanager.h"
#include "renderer.h"
#include "sprite.h"
#include "scenesplashaut.h"
#include "scenemap.h"
#include "lib/imgui/imgui_impl_sdl2.h"
#include "lib/imgui/imgui_impl_opengl3.h"
#include "inputsystem.h"

Game* Game::sm_pInstance = 0;

Game& Game::GetInstance() {
	if (sm_pInstance == 0) {
		sm_pInstance = new Game();
	}

	return (*sm_pInstance);
}

void Game::DestroyInstance() {
	delete sm_pInstance;
	sm_pInstance = 0;
}

Game::Game() : m_pRenderer(0), m_bLooping(true) {

}

Game::~Game() {
	delete m_pRenderer;
	m_pRenderer = 0;
}

void Game::Quit() {
	m_bLooping = false;
}

bool Game::Initialise() {
	int bbWidth = 800;
	int bbHeight = 600;

	m_pRenderer = new Renderer();
	if (!m_pRenderer->Initialise(false)) {
		LogManager::GetInstance().Log("Renderer failed to initialise!");
		return false;
	}

	bbWidth = m_pRenderer->GetWidth();
	bbHeight = m_pRenderer->GetHeight();

	m_pInputSystem = new InputSystem();
	if (!m_pInputSystem->Initialise()) {
		LogManager::GetInstance().Log("Failed to initialise input system");
		return false;
	}

	Scene* pAutScene = 0;
	pAutScene = new SceneSplashAut();
	if (!pAutScene->Initialise(*m_pRenderer)) {
		LogManager::GetInstance().Log("Failed to initialise Aut screen scene");
		return false;
	}
	m_scene.push_back(pAutScene);
	Scene* pScene = 0;
	pScene = new SceneMap();
	if (!pScene->Initialise(*m_pRenderer)) {
		LogManager::GetInstance().Log("Failed to initialise game screen scene");
		return false;
	}
	m_scene.push_back(pScene);
	m_iCurrentScene = 0;


	m_iLastTime = SDL_GetPerformanceCounter();

	m_pRenderer->SetClearColour(0, 255, 255);
	return true;
}

bool Game::DoGameLoop()
{
	const float stepSize = 1.0f / 60.0f;
	// TODO: Process input here!
	m_pInputSystem->ProcessInput();
	if (m_bLooping)
	{
		Uint64 current = SDL_GetPerformanceCounter();
		float deltaTime = (current - m_iLastTime) / static_cast<float>(SDL_GetPerformanceFrequency());
		m_iLastTime = current;
		m_fExecutionTime += deltaTime;
		Process(deltaTime);
#ifdef USE_LAG
		m_fLag += deltaTime;
		int innerLag = 0;
		while (m_fLag >= stepSize)
		{
			Process(stepSize);
			m_fLag -= stepSize;
			++m_iUpdateCount;
			++innerLag;
		}
#endif //USE_LAG
		Draw(*m_pRenderer);
	}
	return m_bLooping;
}
void Game::Process(float deltaTime)
{
	ProcessFrameCounting(deltaTime);

	// TODO: Add game objects to process here!

	m_scene[m_iCurrentScene]->Process(deltaTime, *m_pInputSystem);
}

void Game::Draw(Renderer& renderer)
{
	++m_iFrameCount;
	renderer.Clear();
	// TODO: Add game objects to draw here!
	m_scene[m_iCurrentScene]->Draw(renderer);
	DebugDraw();

	renderer.Present();
}
void Game::ProcessFrameCounting(float deltaTime)
{
	// Count total simulation time elapsed:
	m_fElapsedSeconds += deltaTime;
	// Frame Counter:
	if (m_fElapsedSeconds > 1.0f)
	{
		m_fElapsedSeconds -= 1.0f;
		m_iFPS = m_iFrameCount;
		m_iFrameCount = 0;
	}
}

void Game::DebugDraw()
{
	if (m_bShowDebugWindow)
	{
		bool open = true;
		ImGui::Begin("Debug Window", &open, ImGuiWindowFlags_MenuBar); ImGui::Text("COMP710 GP Framework (%s)", "2024, S2");

		if (ImGui::Button("Quit"))
		{
			Quit();
		}

		ImGui::SliderInt("Active scene", &m_iCurrentScene, 0, m_scene.size() - 1, "%d"); 
		m_scene[m_iCurrentScene]->DebugDraw();

		ImGui::End();
	}
}


void Game::ToggleDebugWindow()
{
	m_bShowDebugWindow = !m_bShowDebugWindow;

	m_pInputSystem->ShowMouseCursor(m_bShowDebugWindow);
}

void Game::NextScene()
{
	if (m_iCurrentScene < (int)m_scene.size() - 1)
		m_iCurrentScene++;
}