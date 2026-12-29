#include "game_screens.h"
#include "engine.h"
#include "enemy_spawner.h"

#include "entities/player.h"

#include "keybind.h"
#include "ui_utils.h"
#include "upgrade.h"
#include "boid_sim.h"

#include <raylib.h>
#include <stddef.h>
#include <stdio.h>

/* screen function decls */

Color UiAdj(Color in);

void EnterInGame(GameState * state);
void ExitInGame(GameState * state);

void PauseGame(GameState * state);
void UnpauseGame(GameState * state);

GameScreen keybindsCallback;
void EnterKeybinds(GameState * state);

Upgrade choices[2];
void EnterUpgrade(GameState * state);

void UpdateMainMenu(GameState * state);
void UpdateKeybinds(GameState * state);

// weird hack
BoidSim menuSim = (BoidSim) {
    .goalX = 250.0f,
    .goalY = 250.0f,
    .boidCapacity = 10,
    .boidLookup = (size_t[]) {0, 1, 2, 3, 4, 5, 6 ,7, 8, 9},
    .boidLookupInverse = (size_t[]) {0, 1, 2, 3, 4, 5, 6 ,7, 8, 9},
    .boidCount = 10,
    .boids = (Boid[]) {
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.0f, .y = 250.9f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.1f, .y = 250.8f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.2f, .y = 250.7f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.3f, .y = 250.6f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.4f, .y = 250.5f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.5f, .y = 250.4f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.6f, .y = 250.3f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.7f, .y = 250.2f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.8f, .y = 250.1f},
        (Boid) {.dx = 0.0f, .dy = 0.0f, .theta = 0.0f, .oldTheta = 0.0f, .r = 0.0f, .maxSpeed = 2.5f,
            .maxLinearAcc = 1.0f, .maxRadialAcc = 1.0f, .x = 250.9f, .y = 250.0f}
    },
};

void UpdateInGame(GameState * state);
void UpdateInGamePaused(GameState * state);
void UpdateDeathScreen(GameState * state);
void UpdateUpgrade(GameState * state);

/* screen function decls end */

void UpdateGameScreen(GameState * state)
{
    switch (state->screen)
    {
        case MAIN_MENU:
            UpdateMainMenu(state);
            break;

        case KEYBINDS_MENU:
            UpdateKeybinds(state);
            break;

        case IN_GAME:
            UpdateInGame(state);
            break;

        case IN_GAME_PAUSED:
            UpdateInGamePaused(state);
            break;

        case DEATH_SCREEN:
            UpdateDeathScreen(state);
            break;

        case UPGRADE_SCREEN:
            UpdateUpgrade(state);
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
            else if (screen == KEYBINDS_MENU) EnterKeybinds(state);
            break;

        case KEYBINDS_MENU:
            state->screen = screen;
            break;

        case IN_GAME:
            if (screen == IN_GAME_PAUSED) PauseGame(state);
            else if (screen == MAIN_MENU) ExitInGame(state);
            else if (screen == KEYBINDS_MENU) EnterKeybinds(state);
            else if (screen == DEATH_SCREEN) state->screen = DEATH_SCREEN;
            else if (screen == UPGRADE_SCREEN) EnterUpgrade(state);
            break;

        case IN_GAME_PAUSED:
            if (screen == IN_GAME) UnpauseGame(state);
            else if (screen == MAIN_MENU)
            {
                UnpauseGame(state);
                ExitInGame(state);
            }
            else if (screen == KEYBINDS_MENU) EnterKeybinds(state);
            break;

        case DEATH_SCREEN:
            if (screen == IN_GAME)
            {
                ExitInGame(state);
                EnterInGame(state);
            }
            else if (screen == MAIN_MENU)
                ExitInGame(state);
            break;

        case UPGRADE_SCREEN:
            if (screen == IN_GAME) state->screen = IN_GAME;
            else if (screen == KEYBINDS_MENU) EnterKeybinds(state);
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

    state->spawner.timeSinceWave = -180;
}

void ExitInGame(GameState * state)
{
    EntityBufferDeinit(state->playerTeam);
    EntityBufferDeinit(state->enemyTeam);

    state->screen = MAIN_MENU;
}

void EnterKeybinds(GameState * state)
{
    keybindsCallback = state->screen;
    state->screen = KEYBINDS_MENU;
}

void EnterUpgrade(GameState * state)
{
    PlayerData * p = (PlayerData *) EntityRefToPtr(state->playerRef)->data;

    state->spawner.waveCounter = 0;
    state->spawner.roundCounter++;

    p->health += p->maxHealth * 0.5f;
    if (p->health > p->maxHealth) p->health = p->maxHealth;

    GetUpgrades(state, choices, 2);
    state->screen = UPGRADE_SCREEN;
}

void PauseGame(GameState * state)
{
    state->screen = IN_GAME_PAUSED;
}

void UnpauseGame(GameState * state)
{
    state->screen = IN_GAME;
}

float mainDtCounter = 0.0f;
void UpdateMainMenu(GameState * state)
{
    Vector2 mousePos = GetScreenToWorld2D(GetMousePosition(), state->cam);
    menuSim.goalX = mousePos.x;
    menuSim.goalY = mousePos.y;

    {
        float dt = (float) state->targetTps / (float) state->targetFps;

        if (mainDtCounter == 0.0f)
        {
            BoidSimTick(&menuSim);
            BoidSimMove(&menuSim, dt);
            mainDtCounter += dt;
        } else  {
            float timeUntilNewTick = 1.0f - mainDtCounter;

            if (dt < timeUntilNewTick)
            {
                BoidSimMove(&menuSim, dt);
                mainDtCounter += dt;

            } else {

                BoidSimMove(&menuSim, timeUntilNewTick);
                BoidSimTick(&menuSim);

                dt -= timeUntilNewTick;
                mainDtCounter = dt;

                BoidSimMove(&menuSim, dt);
            }
        }
    }

    for (int i = 0; i < 10; i++)
    {
        DrawRectangle(
                menuSim.boids[i].x - 5,
                menuSim.boids[i].y - 5, 10, 10, RED);
    }

    Rectangle startGame = (Rectangle) {
        .x = 75.0f,
            .y = 375.0f,
            .width = 175.0f,
            .height = 50.0f
    };

    char mouseOverStart = IsMouseOverBox(state->cam, startGame);

    DrawTextBox(
            startGame,
            "Start Game",
            20.0f,
            mouseOverStart ? MAROON : GRAY,
            mouseOverStart ? WHITE : RAYWHITE
            );

    if (mouseOverStart && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, IN_GAME);

    Rectangle keybinds = (Rectangle) {
        .x = 75.0f,
            .y = 310.0f,
            .width = 175.0f,
            .height = 50.0f
    };

    char mouseOverKeybinds = IsMouseOverBox(state->cam, keybinds);

    DrawTextBox(
            keybinds,
            "Settings",
            20.0f,
            mouseOverKeybinds ? MAROON : GRAY,
            mouseOverKeybinds ? WHITE : RAYWHITE
            );

    DrawText("Me and the Boids", 75, 50, 40, BLACK);

    if (mouseOverKeybinds && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, KEYBINDS_MENU);
}

int rebindIndex = -1;
void UpdateKeybinds(GameState * state)
{
    DrawText("Keybinds", 20, 50, 20, BLACK);

    char * bindNames[5] = {
        "move up:",
        "move down:",
        "move left:",
        "move right:",
        //"use weapon:",
        "pause:",
    };

    Keybind * binds[5] = {
        &state->upKey,
        &state->downKey,
        &state->leftKey,
        &state->rightKey,
        //&state->shootKey,
        &state->pauseKey,
    };

    for (int i = 0; i < 5; i++)
    {
        DrawText(bindNames[i], 20, 90 + 30 * i, 20, BLACK);

        const char * bindName = KebindGetBindName(binds[i]);

        Rectangle rebind = (Rectangle) {
            .x = 350.0f,
                .y = 87.5f + 30.0f * i,
                .width = 100.0f,
                .height = 25.0f
        };

        char mouseOverRebind = IsMouseOverBox(state->cam, rebind) || i == rebindIndex;

        if (mouseOverRebind && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            if (rebindIndex == i) rebindIndex = -1;
            else rebindIndex = i;
        }

        if (rebindIndex == i) bindName = "[press key]";

        DrawText(bindName, 200, 90 + 30 * i, 20, GRAY);

        DrawTextBox(
                rebind,
                "rebind",
                20.0f,
                mouseOverRebind ? MAROON : GRAY,
                (rebindIndex == i) ? WHITE : BLACK);

        if (rebindIndex == i)
        {
            if (KeybindRebind(binds[rebindIndex])) rebindIndex = -1;
        }
    }

    Rectangle exitMenu = (Rectangle) {
        .x = 425.0f,
        .y = 5.0f,
        .width = 70.0f,
        .height = 30.0f
    };

    char mouseOverExit = IsMouseOverBox(state->cam, exitMenu);

    DrawTextBox(
            exitMenu,
            "Back",
            20.0f,
            mouseOverExit ? MAROON : DARKGRAY,
            mouseOverExit ? WHITE : RAYWHITE
            );

    if (mouseOverExit && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, keybindsCallback);

    DrawText("Target fps", 20, 430, 20, BLACK);

    //DrawRectangle(30, 290, 420, 5, LIGHTGRAY);

    char tmpbuf[64];
    for (int i = 0; i < 10; i++)
    {
        Rectangle fps = (Rectangle) {
            .x = 20.0f + 47.0f * i,
            .y = 460.0f,
            .width = 35.0f,
            .height = 25.0f
        };

        char mouseOverFps = IsMouseOverBox(state->cam, fps);

        sprintf(tmpbuf, "%d", i * 10 + 30);

        DrawTextBox(
                fps,
                tmpbuf,
                20.0f,
                (state->targetFps == i * 10 + 30 || mouseOverFps) ? MAROON : BLANK,
                (state->targetFps == i * 10 + 30) ? WHITE : GRAY
                );

        if (mouseOverFps && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            state->targetFps = i * 10 + 30;
            SetTargetFPS(state->targetFps);
        }

    }
}

void UpdateInGame(GameState * state)
{
    UpdateGameState(
            state,
            &state->timeCounter,
            (float) state->targetTps / (float) state->targetFps
            );

    DrawGameState(state);

    if (state->spawner.timeSinceWave >= 0)
    {
        DrawRectangle(26, 22, 122, 2, UiAdj(GREEN));

        DrawRectangle(
                26,
                22,
                122.0f - 122.0f * (float) (
                    state->spawner.enemiesSpawned - state->spawner.enemiesAlive
                    ) / (float) state->spawner.waveSize,
                2,
                UiAdj(GOLD));

        DrawRectangle(
                26,
                22,
                122.0f - 122.0f * (float) state->spawner.enemiesSpawned / (float) state->spawner.waveSize,
                2,
                UiAdj(RED));

        DrawText("W", 10, 8, 20, UiAdj(BLACK));
        DrawText("ave remaining", 26, 4, 20, UiAdj(BLACK));
    } else {

        if (state->spawner.roundCounter == state->spawner.waveCounter)
        {
            SetGameScreen(state, UPGRADE_SCREEN);
        } else {
            char tmpbuf[64];

            int currentWave = 1 + state->spawner.waveCounter + (state->spawner.roundCounter * (state->spawner.roundCounter - 1)) / 2;

            sprintf(tmpbuf, "Wave %d starts in %d", currentWave, (-state->spawner.timeSinceWave) / 30);
            DrawText(tmpbuf, 10, 8, 20, UiAdj(BLACK));
        }
    }

    PlayerData * p = (PlayerData *) EntityRefToPtr(state->playerRef)->data;

    if (p->health <= 0.0f) SetGameScreen(state, DEATH_SCREEN);

    DrawText("Health", 10, 26, 20, UiAdj(BLACK));
    DrawRectangle(10, 44, 64, 2, UiAdj(RED));
    DrawRectangle(
            10,
            44,
            64.0f * (float) p->health / (float) p->maxHealth,
            2,
            UiAdj(GREEN));

    KeybindPoll(&state->pauseKey);
    if (IS_PRESSED(state->pauseKey.keyinfo))
    {
        KeybindReset(&state->pauseKey);
        SetGameScreen(state, IN_GAME_PAUSED);
    }
    KeybindReset(&state->pauseKey);
}

void UpdateInGamePaused(GameState * state)
{
    DrawGameState(state);

    if (state->spawner.timeSinceWave >= 0)
    {
        DrawRectangle(26, 22, 122, 2, UiAdj(GREEN));

        DrawRectangle(
                26,
                22,
                122.0f - 122.0f * (float) (
                    state->spawner.enemiesSpawned - state->spawner.enemiesAlive
                    ) / (float) state->spawner.waveSize,
                2,
                UiAdj(YELLOW));

        DrawRectangle(
                26,
                22,
                122.0f - 122.0f * (float) state->spawner.enemiesSpawned / (float) state->spawner.waveSize,
                2,
                UiAdj(RED));

        DrawText("W", 10, 8, 20, UiAdj(BLACK));
        DrawText("ave remaining", 26, 4, 20, UiAdj(BLACK));
    } else {
        char tmpbuf[64];

        int currentWave = 1 + state->spawner.waveCounter + (state->spawner.roundCounter * (state->spawner.roundCounter - 1)) / 2;

        sprintf(tmpbuf, "Wave %d starts in %d", currentWave, (-state->spawner.timeSinceWave) / 30);
        DrawText(tmpbuf, 10, 8, 20, UiAdj(BLACK));
    }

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
    if (IS_PRESSED(state->pauseKey.keyinfo))
    {
        KeybindReset(&state->pauseKey);
        SetGameScreen(state, IN_GAME);
    }
    KeybindReset(&state->pauseKey);

    Rectangle exitGame = (Rectangle) {
        .x = 450.0f,
            .y = 5.0f,
            .width = 45.0f,
            .height = 30.0f
    };

    char mouseOverExit = IsMouseOverBox(state->cam, exitGame);

    DrawTextBox(
            exitGame,
            "Exit",
            20.0f,
            mouseOverExit ? MAROON : DARKGRAY,
            mouseOverExit ? WHITE : RAYWHITE
            );

    if (mouseOverExit && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, MAIN_MENU);

    Rectangle settings = (Rectangle) {
        .x = 175.0f,
            .y = 300.0f,
            .width = 150.0f,
            .height = 25.0f
    };

    char mouseOverSettings = IsMouseOverBox(state->cam, settings);

    DrawTextBox(
            settings,
            "settings",
            20.0f,
            mouseOverSettings ? MAROON : DARKGRAY,
            mouseOverSettings ? WHITE : RAYWHITE
            );

    if (mouseOverSettings && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, KEYBINDS_MENU);
}

void UpdateDeathScreen(GameState * state)
{
    Rectangle mainMenu = (Rectangle) {
        .x = 150.0f,
        .y = 225.0f,
        .width = 200.0f,
        .height = 50.0f
    };

    char mouseOverMainMenu = IsMouseOverBox(state->cam, mainMenu);

    Color haze = (Color) {
        .r = 0,
        .g = 0,
        .b = 0,
        .a = 100
    };

    DrawRectangle(0, 0, 500, 500, haze);

    DrawTextBox(
            mainMenu,
            "main menu",
            20.0f,
            mouseOverMainMenu ? MAROON : DARKGRAY,
            mouseOverMainMenu ? WHITE : RAYWHITE
            );

    if (mouseOverMainMenu && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, MAIN_MENU);

    Rectangle reset = (Rectangle) {
        .x = 175.0f,
        .y = 300.0f,
        .width = 150.0f,
        .height = 25.0f
    };

    char mouseOverReset = IsMouseOverBox(state->cam, reset);

    DrawTextBox(
            reset,
            "new game",
            20.0f,
            mouseOverReset ? MAROON : DARKGRAY,
            mouseOverReset ? WHITE : RAYWHITE
            );

    if (mouseOverReset && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, IN_GAME);

    Rectangle deathMsg = (Rectangle) {
        .x = 100.0f,
        .y = 150.0f,
        .width = 300.0f,
        .height = 50.0f
    };

    DrawTextBox(deathMsg, "You Died", 20.0f, BLANK, WHITE);
}

void UpdateUpgrade(GameState * state)
{
    DrawGameState(state);

    Color haze = (Color) {
        .r = 0,
        .g = 0,
        .b = 0,
        .a = 100
    };

    DrawRectangle(0, 0, 500, 500, haze);

    DrawText("Select an upgrade", 10, 8, 20, UiAdj(BLACK));

    Rectangle settings = (Rectangle) {
        .x = 175.0f,
            .y = 400.0f,
            .width = 150.0f,
            .height = 25.0f
    };

    Rectangle upgradeOne = (Rectangle) {
        .x = 100.0f,
            .y = 200.0f,
            .width = 300.0f,
            .height = 75.0f
    };

    Rectangle upgradeTwo = (Rectangle) {
        .x = 100.0f,
            .y = 100.0f,
            .width = 300.0f,
            .height = 75.0f
    };

    Vector2 mousePos = GetMousePosition();
    mousePos = GetScreenToWorld2D(mousePos, state->cam);

    char mouseOverSettings = IsMouseOverBox(state->cam, settings);
    char mouseOverU1 = IsMouseOverBox(state->cam, upgradeOne);
    char mouseOverU2 = IsMouseOverBox(state->cam, upgradeTwo);

    DrawTextBox(
            settings,
            "settings",
            20.0f,
            mouseOverSettings ? MAROON : DARKGRAY,
            mouseOverSettings ? WHITE : RAYWHITE
            );

    DrawTextBox(
            upgradeOne,
            (char *) UpgradeNames[choices[0]],
            20.0f,
            mouseOverU1 ? MAROON : DARKGRAY,
            mouseOverU1 ? WHITE : RAYWHITE
            );

    DrawTextBox(
            upgradeTwo,
            (char *) UpgradeNames[choices[1]],
            20.0f,
            mouseOverU2 ? MAROON : DARKGRAY,
            mouseOverU2 ? WHITE : RAYWHITE
            );

    if (mouseOverSettings && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        SetGameScreen(state, KEYBINDS_MENU);

    if (mouseOverU1) DrawText(UpgradeDescriptions[choices[0]], mousePos.x + 20.0f, mousePos.y, 20, WHITE);
    if (mouseOverU2) DrawText(UpgradeDescriptions[choices[1]], mousePos.x + 20.0f, mousePos.y, 20, WHITE);

    if (mouseOverU1 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        ApplyUpgrade(state, choices[0]);
        SetGameScreen(state, IN_GAME);
    }

    if (mouseOverU2 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        ApplyUpgrade(state, choices[1]);
        SetGameScreen(state, IN_GAME);
    }
}

/* screen functions end */
