#pragma once


class Renderer;
class Sprite;
class InputSystem;
class Node;

class Entity
{
public:
    Entity();
    virtual ~Entity();
    virtual bool Initialise(Renderer& renderer);
    virtual void Process(float deltaTime, InputSystem& inputSystem);
    virtual void Draw(Renderer& renderer);
    void setGrid(Node(*grid)[13]);
    float getX();
    float getY();
    void setSpawn(int x, int y);

protected:
    void syncPos();
    bool isCollideWithWalls(float x, float y);

protected:
    Sprite* m_pSprite;
    Node(*m_pGrid)[13];
    int m_speed;
    int m_vision;
    float m_velocityX;
    float m_velocityY;
    float m_posX;
    float m_posY;

};


