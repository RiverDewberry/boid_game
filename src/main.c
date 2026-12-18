#include <raylib.h>

#include "engine.h"
#include "entities/player.h"

int main(int argc, char ** argv)
{
    /* INIT */
    InitWindow(500, 500, "Me and the boids");
    InitAudioDevice();
    ChangeDirectory(GetDirectoryPath(*argv));

    SetTargetFPS(60);

    GameState state = GameStateInit();

    Entity player = PlayerInit();
    AddEntity(&state.playerTeam, player);

    float timeCounter = 0.0f;

    int tps = 30;
    int fps = 60;

    while (!WindowShouldClose())
    {
        UpdateGameState(&state, &timeCounter, (float) tps / (float) fps);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawGameState(&state);

        EndDrawing();
    }

    /* DEINIT */
    GameStateDeinit(&state);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
