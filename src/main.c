#include <raylib.h>

#include "engine.h"
#include "entities/player.h"

int main(int argc, char ** argv)
{
    /* INIT */
    InitWindow(500, 500, "Me and the boids");
    InitAudioDevice();
    ChangeDirectory(GetDirectoryPath(*argv));

    SetTargetFPS(20);

    GameState state = GameStateInit();

    Entity player = PlayerInit();
    AddEntity(&state.playerTeam, player);

    float timeCounter = 0.0f;

    int tps = 20;
    int fps = 20;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_UP))
        {
            fps += 10;
            if (fps > 60) fps = 60;
            SetTargetFPS(fps);
        }

        if (IsKeyPressed(KEY_DOWN))
        {
            fps -= 10;
            if (fps < 20) fps = 10;
            SetTargetFPS(fps);
        }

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
