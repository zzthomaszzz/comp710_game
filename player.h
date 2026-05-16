#pragma once

#include "entity.h"

class Renderer;
class InputSystem;

class Player : public Entity
{
public:
    Player();
    virtual ~Player();
    virtual bool Initialise(Renderer& renderer);
    virtual void Process(float deltaTime, InputSystem& inputSystem);
    virtual void Draw(Renderer& renderer);
    void PickUpTreasure();
    bool HasTreasure() const;
    void Kill();
    bool IsAlive() const;

protected:
    bool m_bAlive;
    bool m_bHasTreasure;
};
