#include "game_screens.h"
#include "engine.h"

#include "entities/player.h"

#include "ui_utils.h"
#include <raylib.h>

/* screen function decls */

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

void EnterInGame(GameState * state)
{
    state->playerTeam = EntityBufferInit(256, 128);
    state->enemyTeam = EntityBufferInit(256, 128);

    state->screen = IN_GAME;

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

    char mouseOverStart = IsMouseOverBox(startGame);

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
    //UpdateGameState(
    //        state,
    //        &state->timeCounter,
    //        (float) state->targetTps / (float) state->targetFps
    //        );
    UpdateGameState(
            state,
            &state->timeCounter,
            1.0f
            );

    DrawGameState(state);
}

void UpdateInGamePaused(GameState * state)
{
    UpdateInGame(state);
}

/* screen functions end */
