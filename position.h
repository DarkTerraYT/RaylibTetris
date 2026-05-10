#pragma once

struct Position
{
    Position() : row(0), column(0) {}
    Position(int row, int column);
    int row;
    int column;
};