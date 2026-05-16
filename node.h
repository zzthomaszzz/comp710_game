#pragma once

class Sprite;
class Renderer;

enum TileType {
    Path = 0,
    Wall = 1,
    PlayerSpawn = 2,
    Guard_1 = 3,
	Guard_2 = 4,
	Guard_3 = 5,
    Treasure = 6,
};

class Node 
{
public:
	Node();
	~Node();

	bool initialise(int x, int y, int gridX, int gridY, TileType tileType, Renderer& renderer);
	void setTileType(TileType tileType);
	void Draw(Renderer& renderer);
	bool isWalkable();
	float getX();
	float getY();
	int getGridX();
	int getGridY();
	TileType getTileType();

protected:
	int m_x;
	int m_y;
	int m_gridX;
	int m_gridY;
	TileType m_tileType;

private:
	Sprite* m_pSprite;
};