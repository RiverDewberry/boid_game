#include <raylib.h>

#include "global_state.h"

int main(int argc, char ** argv)
{
    /* INIT */
    InitWindow(500, 500, "Me and the boids");
    InitAudioDevice();
    ChangeDirectory(GetDirectoryPath(*argv));

    GameScreen screen = IN_GAME;
    GameState state;

    while (!WindowShouldClose())
    {
        
    }

    /* DEINIT */
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
