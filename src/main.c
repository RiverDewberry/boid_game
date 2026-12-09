#include <raylib.h>

#include "boid_sim.h"
#include "global_state.h"

#include <stdio.h>

void DrawBoids(BoidSim * sim)
{
    for(size_t i = 0; i < sim->boidCount; i++)
    {
        size_t index = sim->boidLookup[i];
        Boid boid = sim->boids[index];

        DrawCircle(boid.x/2.0f, boid.y/2.0f, 5, RED);
    }
}

int main(int argc, char ** argv)
{
    /* INIT */
    InitWindow(500, 500, "Me and the boids");
    InitAudioDevice();
    ChangeDirectory(GetDirectoryPath(*argv));

    SetTargetFPS(30);

    GameScreen screen = IN_GAME;
    GameState state;

    BoidSim testSim = BoidSimInit(1024, 512);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        {
            Boid newBoid = BoidInit(GetMouseX() * 2, GetMouseY() * 2);
            AddBoid(&testSim, newBoid);
//            printf("%lu\n", testSim.boidCount);
        }

        testSim.goalX = GetMouseX() * 2;
        testSim.goalY = GetMouseY() * 2;
        
        BoidSimTick(1.0f, &testSim);
        DrawBoids(&testSim);

        EndDrawing();
    }

    /* DEINIT */
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
