#include "grid.h"
#include <iostream>
#include "colors.h"

Grid::Grid()
{
    numRows = 20;
    numCols = 10;
    cellSize = 30;
    colors = GetCellColors();
    Initialize();

}

void Grid::Initialize()
{
    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            grid[row][column] = 0;
        }
    }
}

void Grid::Print()
{
    
    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            std::cout << grid[row][column] << " ";
        }
        std::cout << std::endl;
    }
}

void Grid::Draw()
{
    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            DrawRectangle(column * cellSize + 10, row * cellSize + 10, cellSize - 1, cellSize - 1, colors[grid[row][column]]);
        }
    }
}

int Grid::CheckCompleteRows()
{
    int completed = 0;
    for (int row = numRows - 1; row >= 0; row--)
    {
        if (IsRowFull(row))
        {
            ClearRow(row);
            completed++;
        }
        else if (completed > 0)
        {
            MoveRowDown(row, completed);
        }
    }
    return completed;
}

bool Grid::IsCellOutside(int row, int column)
{
    return (row < 0 || row >= numRows || column < 0 || column >= numCols);
}
bool Grid::IsCellEmpty(int row, int column)
{
    return grid[row][column] == 0;
}

bool Grid::IsRowFull(int row)
{
    for (int column = 0; column < numCols; column++)
    {
        if (grid[row][column] == 0)
        {
            return false;
        }
    }
    return true;
}

void Grid::MoveRowDown(int row, int rows)
{
    for (int column = 0; column < numCols; column++)
    {
        grid[row + rows][column] = grid[row][column];
        grid[row][column] = 0;
    }
}

void Grid::ClearRow(int row)
{
    for (int column = 0; column < numCols; column++)
    {
        grid[row][column] = 0;
    }
}
