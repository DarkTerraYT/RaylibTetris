#pragma once
#include "position.h"
#include <vector>
#include <map>
#include <raylib.h>

class Block
{
public:
    Block();
    void Draw(int offsetX = 0, int offsetY = 0);
    void Move(int rows, int columns);
    std::vector<Position> GetCellPositions();
    void Rotate();
    void UndoRotation();
    int id;
    std::map<int, std::vector<Position>> cells;
private:
    int cellSize;
    int rotationState;
    std::vector<Color> colors;
    Position origin;
};