#include <raylib.h>
#include "game.h"
#include "colors.h"
#include <string>
#include <iostream>

using namespace std;

int main () {

    InitWindow(500, 620, "Tetris Clone");
    SetTargetFPS(60);

    Font font = LoadFontEx("assets/fonts/monogram.ttf", 64, 0, 0);

    Game game;

    while (WindowShouldClose() == false)
    {
        UpdateMusicStream(game.music);

        game.Update();
        BeginDrawing();
        ClearBackground(gray);
        DrawTextEx(font, "Score", {360,15}, 38, 2, WHITE);
        DrawTextEx(font, "Next", {365,175}, 38, 2, WHITE);
        if (game.gameOver)
        {
            DrawTextEx(font, "GAME OVER", {320, 450}, 38, 2, RED);
        }
        DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, lightGray);

        char scoreText[10];
        sprintf(scoreText, "%d", game.score);
        Vector2 textSize = MeasureTextEx(font, scoreText, 38, 2);
        Vector2 textPosition = {320 + (170 - textSize.x) / 2, 55 + (60 - textSize.y) / 2};

        DrawTextEx(font, scoreText, textPosition, 38, 2, WHITE);
        DrawRectangleRounded({320, 215, 170, 170}, 0.3, 6, lightGray);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
}