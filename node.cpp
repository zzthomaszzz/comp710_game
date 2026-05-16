#include "node.h"
#include "sprite.h"
#include "renderer.h"
#include "logmanager.h"

Node::Node() 
    :m_x{ 0 }
, m_y{ 0 }
, m_tileType{ Path } 
, m_pSprite {0}
, m_gridX {0}
, m_gridY {0}
{

}

bool Node::initialise(int x, int y, int gridX, int gridY, TileType tileType, Renderer& renderer) {
    m_x = x;
    m_y = y;
    m_tileType = tileType;
    m_gridX = gridX;
    m_gridY = gridY;
    switch (m_tileType)
    {
    case PlayerSpawn:
        m_pSprite = renderer.CreateSprite("../assets/spawn_tile.png");
        break;
    case Wall:
        m_pSprite = renderer.CreateSprite("../assets/wall_tile.png");
        break;
    case Path:
        m_pSprite = renderer.CreateSprite("../assets/path_tile.png");
        break;
    case Treasure:
        m_pSprite = renderer.CreateSprite("../assets/treasure_tile.png");
        break;
    default:
        m_pSprite = renderer.CreateSprite("../assets/path_tile.png");
        break;
    }
    m_pSprite->SetX(m_x);
    m_pSprite->SetY(m_y);
    return 1;
}

Node::~Node() {
    delete m_pSprite;
    m_pSprite = 0;
}

void Node::setTileType(TileType tileType) {
	m_tileType = tileType;
}

void Node::Draw(Renderer& renderer) {
    m_pSprite->Draw(renderer);
}

bool Node::isWalkable() {
    if (m_tileType == Wall) {
        return false;
    }
    return true;
}

float Node::getX() {
    return (float)m_x;
}

float Node::getY() {
    return (float)m_y;
}

int Node::getGridX(){
    return m_gridX;
}

int Node::getGridY() {
    return m_gridY;
}

TileType Node::getTileType() {
    return m_tileType;
}