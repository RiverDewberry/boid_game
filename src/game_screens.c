#include "game_screens.h"
#include "engine.h"
#include "enemy_spawner.h"

#include "entities/player.h"

#include "ui_utils.h"
#include <raylib.h>

/* screen function decls */

Color UiAdj(Color in);

void EnterInGame(GameState * state);
void ExitInGame(GameState * state);

void PauseGame(GameState * state);
void UnpauseGame(GameState * state);

void UpdateMainMenu(GameState * state);
void UpdateInGame(GameState * state);
void UpdateInGamePaused(GameState * state);

/* screen function decls end */

void UpdateGameScreen(GameState * state)
{
    switch (state->screen)
    {
        case MAIN_MENU:
            UpdateMainMenu(state);
            break;

        case IN_GAME:
            UpdateInGame(state);
            break;

        case IN_GAME_PAUSED:
            UpdateInGamePaused(state);
            break;
    }
}

void SetGameScreen(GameState * state, GameScreen screen)
{
    if (screen == state->screen) return;

    switch (state->screen)
    {
        case MAIN_MENU:
            if (screen == IN_GAME) EnterInGame(state);
            else if (screen == IN_GAME_PAUSED)
            {
                EnterInGame(state);
                PauseGame(state);
            }
            break;

        case IN_GAME:
            if (screen == IN_GAME_PAUSED) PauseGame(state);
            else if (screen == MAIN_MENU) ExitInGame(state);
            break;

        case IN_GAME_PAUSED:
            if (screen == IN_GAME) UnpauseGame(state);
            else if (screen == MAIN_MENU)
            {
                UnpauseGame(state);
                ExitInGame(state);
            }
            break;
    }
}

/* screen functions */

Color UiAdj(Color in)
{
    return (Color) {
        .a = 1.0f * in.a,
        .r = in.r,
        .g = in.g,
        .b = in.b
    };
}

void EnterInGame(GameState * state)
{
    state->playerTeam = EntityBufferInit(256, 128);
    state->enemyTeam = EntityBufferInit(256, 128);

    state->screen = IN_GAME;
    state->spawner = EnemySpawnerInit(NORMAL_DIFFFICULTY);

    CreatePlayerInGame(state);
}

void ExitInGame(GameState * state)
{
    EntityBufferDeinit(state->playerTeam);
    EntityBufferDeinit(state->enemyTeam);

    state->screen = MAIN_MENU;
}

void PauseGame(GameState * state)
{
    state->screen = IN_GAME_PAUSED;
}

void UnpauseGame(GameState * state)
{
    state->screen = IN_GAME;
}

void UpdateMainMenu(GameState * state)
{
    Rectangle startGame = (Rectangle) {
        .x = 75.0f,
        .y = 350.0f,
        .width = 175.0f,
        .height = 75.0f
    };

    char mouseOverStart = IsMouseOverBox(state->cam, startGame);

    DrawTextBox(
            startGame,
            "Start Game",
            20.0f,
            mouseOverStart ? MAROON : DARKBLUE,
            mouseOverStart ? WHITE : RAYWHITE
            );

    if (mouseOverStart && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, IN_GAME);
}

void UpdateInGame(GameState * state)
{
    UpdateGameState(
            state,
            &state->timeCounter,
            (float) state->targetTps / (float) state->targetFps
            );

    DrawGameState(state);

    DrawRectangle(26, 22, 122, 2, UiAdj(BLACK));

    DrawRectangle(
            26,
            22,
            122.0f - 122.0f * (float) (
                state->spawner.enemiesSpawned - state->spawner.enemiesAlive
                ) / (float) state->spawner.waveSize,
            2,
            UiAdj(GREEN));

    DrawRectangle(
            26,
            22,
            122.0f - 122.0f * (float) state->spawner.enemiesSpawned / (float) state->spawner.waveSize,
            2,
            UiAdj(RED));

    DrawText("W", 10, 8, 20, UiAdj(BLACK));
    DrawText("ave remaining", 26, 4, 20, UiAdj(BLACK));

    PlayerData * p = (PlayerData *) EntityRefToPtr(state->playerRef)->data;

    DrawText("Health", 10, 26, 20, UiAdj(BLACK));
    DrawRectangle(10, 44, 64, 2, UiAdj(RED));
    DrawRectangle(
            10,
            44,
            64.0f * (float) p->health / (float) p->maxHealth,
            2,
            UiAdj(GREEN));

    KeybindPoll(&state->pauseKey);
    if (IS_DOWN(state->pauseKey.keyinfo))
    {
        KeybindReset(&state->pauseKey);
        SetGameScreen(state, IN_GAME_PAUSED);
    }
    KeybindReset(&state->pauseKey);
}

void UpdateInGamePaused(GameState * state)
{
    DrawGameState(state);

    DrawRectangle(26, 22, 122, 2, UiAdj(BLACK));

    DrawRectangle(
            26,
            22,
            122.0f - 122.0f * (float) (
                state->spawner.enemiesSpawned - state->spawner.enemiesAlive
                ) / (float) state->spawner.waveSize,
            2,
            UiAdj(GREEN));

    DrawRectangle(
            26,
            22,
            122.0f - 122.0f * (float) state->spawner.enemiesSpawned / (float) state->spawner.waveSize,
            2,
            UiAdj(RED));

    DrawText("W", 10, 8, 20, UiAdj(BLACK));
    DrawText("ave remaining", 26, 4, 20, UiAdj(BLACK));

    PlayerData * p = (PlayerData *) EntityRefToPtr(state->playerRef)->data;

    DrawText("Health", 10, 26, 20, UiAdj(BLACK));
    DrawRectangle(10, 44, 64, 2, UiAdj(RED));
    DrawRectangle(
            10,
            44,
            64.0f * (float) p->health / (float) p->maxHealth,
            2,
            UiAdj(GREEN));

    Rectangle unpauseGame = (Rectangle) {
        .x = 150.0f,
        .y = 225.0f,
        .width = 200.0f,
        .height = 50.0f
    };

    char mouseOverUnpause = IsMouseOverBox(state->cam, unpauseGame);

    Color haze = (Color) {
        .r = 0,
        .g = 0,
        .b = 0,
        .a = 100
    };

    DrawRectangle(0, 0, 500, 500, haze);

    DrawTextBox(
            unpauseGame,
            "Paused (resume)",
            20.0f,
            mouseOverUnpause ? MAROON : DARKGRAY,
            mouseOverUnpause ? WHITE : RAYWHITE
            );

    if (mouseOverUnpause && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, IN_GAME);

    KeybindPoll(&state->pauseKey);
    if (IS_DOWN(state->pauseKey.keyinfo))
    {
        KeybindReset(&state->pauseKey);
        SetGameScreen(state, IN_GAME_PAUSED);
    }
    KeybindReset(&state->pauseKey);
}

/* screen functions end */
