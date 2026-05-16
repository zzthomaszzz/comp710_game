#pragma once
#include "vector2.h"
#include <vector>

class Node;

class Pathfinder
{
public:
    std::vector<Vector2> FindPath(Node(*grid)[13],
        int startGX, int startGY,
        int goalGX, int goalGY);
};