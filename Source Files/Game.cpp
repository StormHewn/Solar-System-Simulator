#include "Game.h"
#include "Engine.h"
#include "Planet.h"
#include "Sim History.h"
#include "Playback Renderer.h"
#include "UI/UI Bool.h"
#include "UI/UI Expander.h"
#include "UI/UI String.h"
// #include "TableCollisionManager.h"
#include "CollisionManager.h"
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
    CollisionManager cManager(5);
    string sFoo = "Ping!";
    UIString ping = UIString([&sFoo](){return sFoo;}, [&sFoo](string val){sFoo = val;});
    CollisionManager* expanderTarget = new CollisionManager(0);
    expanderTarget->AddElement(&ping);
    cManager.AddElement(expanderTarget, {40, 40}, {40, 160});
    cManager.AddElement(new UIExpander(expanderTarget), {80, 80}, {20, 20});
    cManager.UpdateHitbox({20, 20}, {200, 50});
    Vector2 mousePressLocation;
    float dragThreshold = 5;
    
    // Setup
    InitWindow(1280, 720, "Solar System Simulator!");
    SetTargetFPS(60);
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
            DrawText(sFoo.c_str(), 200, 250, 30, WHITE);
            DrawText(std::to_string(GetFPS()).c_str(), 200, 300, 30, WHITE);
        EndDrawing();
    }
    CloseWindow();
}