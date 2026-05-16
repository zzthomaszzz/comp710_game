
#include "player.h"
#include "renderer.h"
#include "entity.h"
#include "sprite.h"
#include "inputsystem.h"
#include "logmanager.h"

Player::Player()
	: Entity()
	, m_bAlive{ true }
	, m_bHasTreasure{ false }
{

}


Player::~Player() {
	delete m_pSprite;
	m_pSprite = 0;
}

bool Player::Initialise(Renderer& renderer) {
	m_pSprite = renderer.CreateSprite("../assets/player.png");
	m_speed = 150;
	return true;
}

void Player::Process(float deltaTime, InputSystem& inputSystem) {
	ButtonState leftArrowState = (inputSystem.GetKeyState(SDL_SCANCODE_LEFT));
	ButtonState rightArrowState = (inputSystem.GetKeyState(SDL_SCANCODE_RIGHT));

	int horizontal_movement = 0;
	if (leftArrowState == BS_HELD || leftArrowState == BS_PRESSED)
	{
		horizontal_movement = -1;
	}
	if (rightArrowState == BS_HELD || rightArrowState == BS_PRESSED)
	{
		horizontal_movement = 1;
	}

	float nextX = m_posX + (horizontal_movement * m_speed * deltaTime);
	if (!isCollideWithWalls(nextX, m_posY)) {
		if (nextX > 0) {
			m_posX = nextX;
		}
	}

	int vertical_movement = 0;
	ButtonState upArrowState = inputSystem.GetKeyState(SDL_SCANCODE_UP);
	ButtonState downArrowState = inputSystem.GetKeyState(SDL_SCANCODE_DOWN);

	if (upArrowState == BS_HELD || upArrowState == BS_PRESSED)
	{
		vertical_movement = -1;
	}
	if (downArrowState == BS_HELD || downArrowState == BS_PRESSED)
	{
		vertical_movement = 1;
	}
	float nextY = m_posY + (vertical_movement * m_speed * deltaTime);
	if (!isCollideWithWalls(m_posX, nextY)) {
		if (nextY > 0) {
			m_posY = nextY;
		}
	}

	syncPos();
}

void Player::Draw(Renderer& renderer)
{
	if (m_pSprite)
	{
		m_pSprite->Draw(renderer);
	}
}

void Player::Kill()
{
	m_bAlive = false;
}

bool Player::IsAlive() const
{
	return m_bAlive;
}

void Player::PickUpTreasure() 
{ 
	m_bHasTreasure = true; 
}

bool Player::HasTreasure() const 
{ 
	return m_bHasTreasure; 
}



