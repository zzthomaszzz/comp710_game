#include "scenesplashaut.h"
#include "./lib/imgui/imgui.h"

#include "renderer.h"
#include "sprite.h"
#include "game.h"

#include <cassert>

SceneSplashAut::SceneSplashAut()
	: m_pAut{ 0 }
	, m_counter{ 0.0f }
	, m_fadeDuration{ 1.0f }
	, m_holdDuration{ 2.0f }
	, state {1}
{

}

SceneSplashAut::~SceneSplashAut()
{
	delete m_pAut;
	m_pAut = 0;
}

bool SceneSplashAut::Initialise(Renderer& renderer) 
{
	int screenWidth = renderer.GetWidth();
	int screenHeight = renderer.GetHeight();
	m_pAut = renderer.CreateSprite("../assets/aut_splash_screen.png");
	m_pAut->SetScale(5.0f);
	m_pAut->SetAlpha(0.0f);
	m_pAut->SetX(screenWidth / 2);
	m_pAut->SetY(screenHeight / 2);
	
	return 1;
}

void SceneSplashAut::Process(float deltaTime, InputSystem& inputSystem) 
{
	if (state == 1) {
		m_counter += deltaTime;
		if (m_counter >= m_fadeDuration) {
			m_counter = 0.0f;
			state = 2;
		}
		m_pAut->SetAlpha(m_counter/m_fadeDuration);
	}
	if (state == 2) {
		m_counter += deltaTime;
		if (m_counter > m_holdDuration) {
			m_counter = 0;
			state = 3;
		}
		m_pAut->SetAlpha(1.0);
	}
	if (state == 3) {
		m_counter += deltaTime;
		if (m_counter >= m_fadeDuration) {
			m_counter = 0.0f;
			state = 4;
		}
		m_pAut->SetAlpha(1 - (m_counter / m_fadeDuration));
	}
	if (state == 4) {
		m_counter += deltaTime;
		if (m_counter > m_holdDuration) {
			m_counter = 0;
			state = 5;
		}
		m_pAut->SetAlpha(0.0);
	}
	if (state == 5) {
		Game::GetInstance().NextScene();
	}
	m_pAut->Process(deltaTime);
}

void SceneSplashAut::Draw(Renderer& renderer)
{
	m_pAut->Draw(renderer);
}

void SceneSplashAut::DebugDraw()
{
	ImGui::Text("Scene: AUT splash screen");
	ImGui::InputFloat("Fade duration", &m_fadeDuration);
	float scale = m_pAut->GetScale();
	ImGui::SliderFloat("Demo scale", &scale, 0.1f, 2.0f, "%.3f");
	m_pAut->SetScale(scale);

}

