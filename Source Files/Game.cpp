#include "Game.h"
#include "Engine.h"
#include "Planet.h"
#include "Sim History.h"
#include "Playback Renderer.h"
#include "UI/UI Bool.h"
#include "UI/UI Expander.h"
#include "UI/UI String.h"
#include "TableCollisionManager.h"
#include "ScatterCollisionManager.h"
#include "raylib.h"
#include "raymath.h"
#define string std::string
using namespace Simulator;

void Game::GameLoop() {
    // Persistent
    Engine engine;
    PlaybackRenderer renderer;
    Camera2D camera;
    bool running = false;

    // Waiting only
    GameWaitingState waitingState = Waiting;
    Collidable* collided;
    ScatterCollisionManager cManager;
    bool bFoo = false;
    string sFoo = "Ping!";
    UIBool UIB = UIBool([&bFoo](){return bFoo;}, [&bFoo](bool value){bFoo = value;});
    UIExpander UIE({50, 50});
    UIE.AddElement(&UIB, {70, 150}, {80, 80});
    cManager.AddElement(&UIE, {100, 100}, {160, 40});
    cManager.UpdateHitbox({20, 20}, {200, 50});
    Vector2 mousePressLocation;
    float dragThreshold = 5;
    
    // Setup
    InitWindow(1280, 720, "Solar System Simulator!");
    SetExitKey(KEY_NULL);
    camera.offset = Vector2{640, 360};
    camera.target = Vector2{0, 0};
    camera.rotation = 0;
    camera.zoom = 1;

    while (!WindowShouldClose())
    {
        // Main Game Loop
        if (running) {

        }
        
        Vector2 mousePos = GetMousePosition();
        StartOfSwitch:
        switch (waitingState) {
            case Waiting: {
                collided = cManager.Collide(mousePos);
                if (collided != nullptr) {
                    collided->Hover();
                    waitingState = Hovering;
                    goto StartOfSwitch;
                }
            break; }
            case Hovering: {
                if (collided->IsHit(mousePos)) {
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        mousePressLocation = mousePos;
                        collided->StartClick();
                        waitingState = Clicking;
                        goto StartOfSwitch;
                    }
                } else {
                    collided->UnHover();
                    collided = nullptr;
                    waitingState = Waiting;
                    goto StartOfSwitch;
                }
            break; }
            case Clicking: {
                if (IsMouseButtonUp(MOUSE_BUTTON_LEFT)) {
                    collided->Activate();
                    if (collided->IsActivated()) {
                        waitingState = Updating;
                    } else {
                        collided->Hover();
                        waitingState = Hovering;
                    }
                    goto StartOfSwitch;
                } else if (Vector2Distance(mousePressLocation, mousePos) > dragThreshold) {
                    waitingState = Dragging;
                    goto StartOfSwitch;
                }
            break; }
            case Dragging: {
                if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                    collided->Drag();
                } else {
                    collided->UnHover();
                    collided = nullptr;
                    waitingState = Waiting;
                    goto StartOfSwitch;
                }
            break; }
            case Updating: {
                collided->Update();
                if (!collided->IsActivated()) {
                    waitingState = Waiting;
                    goto StartOfSwitch;
                }
            break; }
        }

        // Draw
        BeginDrawing();
            ClearBackground(BLACK);
            cManager.Draw();
            DrawText(GetWaitingStateString(waitingState), 200, 200, 30, WHITE);
        EndDrawing();
    }
    CloseWindow();
}