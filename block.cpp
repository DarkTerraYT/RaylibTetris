#include "block.h"
#include "colors.h"

Block::Block()
{
    cellSize = 30;
    rotationState = 0;
    colors = GetCellColors();
}


void Block::Draw(int offsetX, int offsetY)
{
    std::vector<Position> tiles = GetCellPositions();
    for (auto& item: tiles)
    {
        DrawRectangle(item.column * cellSize + offsetX, item.row * cellSize + offsetY, cellSize - 1, cellSize - 1, colors[id]);
    }
}

void Block::Move(int rows, int columns)
{
    origin.row += rows;
    origin.column += columns;
}

std::vector<Position> Block::GetCellPositions()
{
    std::vector<Position> currentCells;
    for (auto& item: cells[rotationState])
    {
        currentCells.push_back(Position(item.row + origin.row, item.column + origin.column));
    }
    return currentCells;
}

void Block::Rotate()
{
    rotationState = (rotationState + 1) % cells.size();
}
void Block::UndoRotation()
{
    rotationState --;
    if (rotationState < 0)
    {
        rotationState = cells.size() - 1;
    }
}