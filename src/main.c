#include <raylib.h>

#include "engine.h"
#include "game_screens.h"

int main(int argc, char ** argv)
{
    /* INIT */
    InitWindow(500, 500, "Me and the boids");
    InitAudioDevice();
    ChangeDirectory(GetDirectoryPath(*argv));

    SetTargetFPS(60);

    GameState state = GameStateInit();

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        UpdateGameScreen(&state);

        EndDrawing();
    }

    /* DEINIT */
    GameStateDeinit(&state);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
