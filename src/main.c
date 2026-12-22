#include <raylib.h>
#include <stdlib.h>
#include <time.h>

#include "engine.h"
#include "game_screens.h"
#include "ui_utils.h"

int main(int argc, char ** argv)
{
    /* INIT */
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(500, 500, "Me and the boids");
    InitAudioDevice();
    ChangeDirectory(GetDirectoryPath(*argv));

    srand(time(NULL)); 

    SetTargetFPS(60);

    GameState state = GameStateInit();
    state.targetFps = 60;

    Camera2D cam;

    while (!WindowShouldClose())
    {
        cam = TargetScreenSpace(500.0f, 500.0f);

        int width = GetScreenWidth();
        int height = GetScreenHeight();

        Vector2 topLeft = (Vector2) {0.0f, 0.0f};
        Vector2 bottomRight = (Vector2) {500.0f, 500.0f};

        topLeft = GetWorldToScreen2D(topLeft, cam);
        bottomRight = GetWorldToScreen2D(bottomRight, cam);

        state.cam = cam;

        BeginDrawing();
        BeginMode2D(cam);

        ClearBackground(RAYWHITE);

        UpdateGameScreen(&state);

        EndMode2D();

        if (width > height)
        {
            DrawRectangle(0, 0, topLeft.x, height, BLACK);
            DrawRectangle(bottomRight.x, 0, width - bottomRight.x, height, BLACK);
        } else if (height > width) {
            DrawRectangle(0, 0, width, topLeft.y, BLACK);
            DrawRectangle(0, bottomRight.y, width, height - bottomRight.y, BLACK);
        }

        EndDrawing();
    }

    /* DEINIT */
    GameStateDeinit(&state);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
