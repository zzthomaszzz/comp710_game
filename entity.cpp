#include "entity.h"
#include "sprite.h"
#include "renderer.h"
#include "inputsystem.h"
#include "node.h"

Entity::Entity() {
	m_pSprite = { 0 };
	m_pGrid = { 0 };
	m_speed = 0;
	m_vision = 0;
	m_velocityX = 0;
	m_velocityY = 0;
	m_posX = 0;
	m_posY = 0;
}

Entity::~Entity() {

}

void Entity::syncPos() {
	if (m_pSprite) {
		m_pSprite->SetX((int)m_posX);
		m_pSprite->SetY((int)m_posY);
	}
}

bool Entity::Initialise(Renderer& renderer) {
	return true;
}


void Entity::setSpawn(int x, int y) {
	m_posX = (float)x;
	m_posY = (float)y;
	syncPos();
}

void Entity::Draw(Renderer& renderer) {

}

void Entity::Process(float deltaTime, InputSystem& inputSystem) {

}

void Entity::setGrid(Node (*grid)[13]) {
	m_pGrid = grid;
}

bool Entity::isCollideWithWalls(float x, float y) {
	int half = 24;
	float topLeft[2] = { x - half, y - half };
	float topRight[2] = { x + half, y - half };
	float bottomLeft[2] = { x - half, y + half };
	float bottomRight[2] = { x + half, y + half };


	int col = (int)(topLeft[0] / 64);
	int row = (int)(topLeft[1] / 64);
	if (!m_pGrid[row][col].isWalkable()) {
		return true;
	}

	col = (int)(topRight[0] / 64);
	row = (int)(topRight[1] / 64);
	if (!m_pGrid[row][col].isWalkable()) {
		return true;
	}

	col = (int)(bottomLeft[0] / 64);
	row = (int)(bottomLeft[1] / 64);
	if (!m_pGrid[row][col].isWalkable()) {
		return true;
	}

	col = (int)(bottomRight[0] / 64);
	row = (int)(bottomRight[1] / 64);
	if (!m_pGrid[row][col].isWalkable()) {
		return true;
	}
	return false;


}

float Entity::getX() {
	return m_posX;
}

float Entity::getY() {
	return m_posY;
}