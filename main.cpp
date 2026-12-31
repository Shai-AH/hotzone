#include "raylib.h"
#include "Game.hpp"


int main() {
    const int screenWidth = 1200;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Raylib Works!");
    InitAudioDevice();

    SetTargetFPS(60);

    Game* game = new Game();
    Music music = LoadMusicStream("Music/background.mp3");
    PlayMusicStream(music);

    while (!WindowShouldClose()) {
        UpdateMusicStream(music);

        if(game->isGameOver() && IsKeyPressed(KEY_ENTER)){
            delete game;
            game = new Game();
        }

        BeginDrawing();
        ClearBackground(BLACK);
        game->Draw();
        game->Update();
        EndDrawing();
    }

    CloseWindow();
    UnloadMusicStream(music);// cleanup
    CloseAudioDevice();

    return 0;
}
