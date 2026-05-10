#include "game.h"
#include <random>

Game::Game()
{
    grid = Grid();
    Reset();
    moveDelay = 0.2f;
    nextMoveTime = GetTime() + moveDelay;
    gameOver = false;
    InitAudioDevice();
    music = LoadMusicStream("assets/music/music.mp3");
    PlayMusicStream(music);

    rotateSound = LoadSound("assets/sounds/rotate.mp3");
    clearSound = LoadSound("assets/sounds/clear.mp3");
}

Game::~Game()
{
    UnloadMusicStream(music);
    UnloadSound(rotateSound);
    UnloadSound(clearSound);
    CloseAudioDevice();
}

Block Game::GetRandomBlock()
{
    if (blocks.empty())
    {
        blocks = GetAllBlocks();
    }
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

std::vector<Block> Game::GetAllBlocks()
{
    return {LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}

void Game::Draw()
{
    grid.Draw();
    currentBlock.Draw(10, 10);
    switch(nextBlock.id)
    {
        case 3:
            nextBlock.Draw(255, 290);
            break;
        case 4:
           nextBlock.Draw(255, 280);
            break; 
        default:
            nextBlock.Draw(270, 270);
            break;
    }
}

void Game::Update()
{
    if (GetTime() >= nextMoveTime)
    {
        MoveBlockDown();
        nextMoveTime += moveDelay;
    }
    HandleInput();
}

void Game::HandleInput()
{
    int keyPressed = GetKeyPressed();
    if (keyPressed == 0)
    {
        return;
    }

    if (gameOver)
    {
        gameOver = false;
        Reset();
    }

    switch (keyPressed)
    {
        case KEY_LEFT:
        case KEY_A:
            MoveBlockLeft();
            break;
        case KEY_RIGHT:
        case KEY_D:
            MoveBlockRight();
            break;
        case KEY_DOWN:
        case KEY_S:
            MoveBlockDown();
            UpdateScore(0, 1);
            break;
        case KEY_UP:
        case KEY_W:
            RotateBlock();
            break;
    }
}

void Game::MoveBlockLeft()
{
    if (gameOver)
    {
        return;
    }

    currentBlock.Move(0, -1);
    if (IsBlockOutside() || IsBlockColliding())
    {
        currentBlock.Move(0, 1);
    }
}

void Game::MoveBlockRight()
{
    if (gameOver)
    {
        return;
    }
    currentBlock.Move(0, 1);
    if (IsBlockOutside() || IsBlockColliding())
    {
        currentBlock.Move(0, -1);
    }
}

void Game::MoveBlockDown()
{
    if (gameOver)
    {
        return;
    }
    currentBlock.Move(1, 0);
    if (IsBlockOutside() || IsBlockColliding())
    {
        currentBlock.Move(-1, 0);
        LockBlock();
    }
}

bool Game::IsBlockOutside()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for (auto& item: tiles)
    {
        if (grid.IsCellOutside(item.row, item.column))
        {
            return true;
        }
    }
    return false;
}
bool Game::IsBlockColliding()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for (auto& item: tiles)
    {
        if (!grid.IsCellEmpty(item.row, item.column))
        {
            return true;
        }
    }
    return false;
}

void Game::RotateBlock()
{
    if (gameOver)
    {
        return;
    }
    currentBlock.Rotate();
    if (IsBlockOutside() || IsBlockColliding())
    {
        currentBlock.UndoRotation();
    }
    else
    {
        PlaySound(rotateSound);
    }
}

void Game::LockBlock()
{
    if (gameOver)
    {
        return;
    }
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for (auto& item: tiles)
    {
        grid.grid[item.row][item.column] = currentBlock.id;
    }

    currentBlock = nextBlock;
    nextBlock = GetRandomBlock();
    int completed = grid.CheckCompleteRows();
    if (completed > 0)
    {
        PlaySound(clearSound);
    }
    UpdateScore(completed, 4);

    if (IsBlockColliding())
    {
        gameOver = true;
    }
}

void Game::Reset()
{
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    nextMoveTime = GetTime() + moveDelay;
    score = 0;
}

void Game::UpdateScore(int completedRows, int moveDownPoints)
{
    if (completedRows > 0)
    {
        score += 100 + (completedRows - 1) * 200;
    }
    score += moveDownPoints;
}
