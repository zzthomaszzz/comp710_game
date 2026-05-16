// COMP710 GP Framework 2022
// This include:
#include "scene.h"
// Local includes:
#include "renderer.h"
// Library includes:
#include <cassert>

Scene::Scene()
{

}
Scene::~Scene()
{

}
bool Scene::Initialise(Renderer& renderer)
{
	return true;
}

void Scene::Process(float deltaTime, InputSystem& inputSystem) {
	
}

void Scene::Draw(Renderer& renderer) {

}

void Scene::DebugDraw() {

}