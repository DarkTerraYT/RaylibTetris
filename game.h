#pragma once
#include "grid.h"
#include "blocks.cpp"
#include <raylib.h>
#include <vector>

class Game
{
public:
    Game();
    ~Game();
    void Draw();
    void Update();
    void HandleInput();
    int score;
    bool gameOver;
    Music music;

private:
    Block GetRandomBlock();
    std::vector<Block> GetAllBlocks();
    void MoveBlockLeft();
    void MoveBlockRight();
    void MoveBlockDown();
    bool IsBlockOutside();
    bool IsBlockColliding();
    void RotateBlock();
    void LockBlock();
    void Reset();
    void UpdateScore(int completedRows, int moveDownPoints);
    Grid grid;
    std::vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;
    float nextMoveTime;
    float moveDelay;
    Sound rotateSound;
    Sound clearSound;
};