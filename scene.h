// COMP710 GP Framework 2025
#ifndef __SCENE_H_
#define __SCENE_H_
// Forward declarations:
class Renderer;
class InputSystem;
// Class declaration:
class Scene
{
	// Member methods:
public:
	Scene();
	virtual ~Scene();
	virtual bool Initialise(Renderer& renderer);
	virtual void Process(float deltaTime, InputSystem& inputSystem);
	virtual void Draw(Renderer& renderer);
	virtual void DebugDraw();
protected:
private:
	Scene(const Scene& scene);
	Scene& operator=(const Scene& scene);
	// Member data:
public:
protected:
};
#endif // !__SCENE_#pragma once
