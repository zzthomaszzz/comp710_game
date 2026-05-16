#pragma once

#include "scene.h"
#include "node.h"



class Renderer;
class Sprite;
class Player;

class ScenePlayerMovement : public Scene
{
public:
	ScenePlayerMovement();
	virtual ~ScenePlayerMovement();

	virtual bool Initialise(Renderer& renderer);
	virtual void Process(float deltaTime, InputSystem& inputSystem);
	virtual void Draw(Renderer& renderer);
	virtual void DebugDraw();

protected:

private:
	ScenePlayerMovement(const ScenePlayerMovement& sceneSplashAut);
	ScenePlayerMovement& operator=(const ScenePlayerMovement& sceneSplashAut);

public:

protected:


private:

};