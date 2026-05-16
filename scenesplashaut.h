#pragma once

#include "scene.h"

class Renderer;
class Sprite;

class SceneSplashAut : public Scene 
{
public:
	SceneSplashAut();
	virtual ~SceneSplashAut();

	virtual bool Initialise(Renderer& renderer);
	virtual void Process(float deltaTime, InputSystem& inputSystem);
	virtual void Draw(Renderer& renderer);
	virtual void DebugDraw();

protected:

private:
	SceneSplashAut(const SceneSplashAut& sceneSplashAut);
	SceneSplashAut& operator=(const SceneSplashAut& sceneSplashAut);

public:

protected:
	Sprite* m_pAut;
	float m_counter;
	float m_fadeDuration;
	float m_holdDuration;
	int state;

private:

};