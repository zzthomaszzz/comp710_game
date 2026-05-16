
#include "pathfinder.h"
#include "node.h"
#include "vector2.h"
#include <queue>

std::vector<Vector2> Pathfinder::FindPath(Node(*grid)[13],
    int startGX, int startGY,
    int goalGX, int goalGY)
{
    struct Cell {
        int  parentX;
        int  parentY;
        bool visited;
    };

    Cell table[10][13] = {};
    for (int y = 0; y < 10; y++)
        for (int x = 0; x < 13; x++) {
            table[y][x].visited = false;
            table[y][x].parentX = -1;
            table[y][x].parentY = -1;
        }

    std::queue<std::pair<int, int>> queue;
    table[startGY][startGX].visited = true;
    queue.push({ startGX, startGY });

    int dirs[4][2] = { {0,-1}, {0,1}, {-1,0}, {1,0} };


    while (!queue.empty())
    {
        int cx = queue.front().first;
        int cy = queue.front().second;
        queue.pop();

        // reached the goal
        if (cx == goalGX && cy == goalGY)
        {
            std::vector<Vector2> path;

            int rx = goalGX;
            int ry = goalGY;

            while (rx != -1 && ry != -1)
            {
                float px = (float)grid[ry][rx].getX();
                float py = (float)grid[ry][rx].getY();
                path.push_back(Vector2(px, py));

                int prevX = table[ry][rx].parentX;
                int prevY = table[ry][rx].parentY;
                rx = prevX;
                ry = prevY;
            }

            std::reverse(path.begin(), path.end());

            // remove start tile (guard is already there)
            if (!path.empty())
                path.erase(path.begin());

            return path;
        }

        // check 4 neighbours
        for (auto& dir : dirs)
        {
            int nx = cx + dir[0];
            int ny = cy + dir[1];

            if (nx < 0 || nx >= 13 || ny < 0 || ny >= 10) continue;
            if (table[ny][nx].visited) continue;
            if (!grid[ny][nx].isWalkable()) continue;

            table[ny][nx].visited = true;
            table[ny][nx].parentX = cx;
            table[ny][nx].parentY = cy;
            queue.push({ nx, ny });
        }
    }

    return {};  // no path found
}