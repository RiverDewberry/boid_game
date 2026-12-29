#include <raylib.h>
#include <stdlib.h>
#include <time.h>

#include "engine.h"
#include "game_screens.h"
#include "ui_utils.h"
#include "boid_sim.h"

void cover()
{
    InitWindow(630, 500, "Me and the boids");
    SetTargetFPS(120);

    BoidSim sim = BoidSimInit(100, 16);
    for (int i = 0; i < 50; i++)
    {
        AddBoid(&sim, BoidInit(315 * 5, 250 * 5 + i, 10 + 0.001 * i, 10, 4));
    }

    HideCursor();

    while (!WindowShouldClose())
    {
        sim.goalX = GetMousePosition().x * 5;
        sim.goalY = GetMousePosition().y * 5;
        BoidSimTick(&sim);
        BoidSimMove(&sim, 1);

        BeginDrawing();

        ClearBackground(LIGHTGRAY);
        DrawRectangle(50, 50, 530, 400, RAYWHITE);

        for (int i = 0; i < 50; i++)
        {
            Boid b = sim.boids[i];

            DrawRectangle(b.x * 0.2f - 5, b.y * 0.2f - 5, 10, 10, MAROON);
        }

        DrawText("Me", 100, 75, 150, BLACK);
        DrawText("and\nthe", 375, 75, 75, DARKGRAY);
        DrawText("B  ids", 100, 275, 150, BLACK);

        EndDrawing();
    }

    CloseWindow();
    BoidSimDeinit(sim);

    return;
}

int main(int argc, char ** argv)
{
    if (argc == 2)
    {
        if (argv[1][0] == 'c')
        {
            if (argv[1][1] == 0)
            {
                cover();
                exit(0);
            }
        }
    }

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
