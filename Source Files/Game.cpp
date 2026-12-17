#include "Game.h"
#include "Engine.h"
#include "Globals.h"
#include "Planet.h"
#include "Sim History.h"
#include "Playback Renderer.h"
#include "UI/UI Bool.h"
#include "UI/UI Expander.h"
#include "UI/UI Manager.h"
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
    UIManager clickManager(5);
    
    // UI Population
    CollisionManager cManager(5);
    string sFoo1 = "Ping!";
    string sFoo2 = "Ack!";
    UIString ping = UIString([&sFoo1](){return sFoo1;}, [&sFoo1](string val){sFoo1 = val;});
    UIString ack  = UIString([&sFoo2](){return sFoo2;}, [&sFoo2](string val){sFoo2 = val;});
    CollisionManager* expanderTarget = new CollisionManager(0);
    expanderTarget->AddElement(&ping);
    expanderTarget->AddElement(&ack );
    cManager.AddElement(expanderTarget, {40, 40}, {40, 160});
    cManager.AddElement(new UIExpander(expanderTarget), {80, 125}, {20, 20});
    cManager.UpdateHitbox({20, 20}, {200, 50});
    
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
        // Makes sure GetKeyQueue() runs properly
        SetStartOfFrameFlag();

        // Main Game Loop
        if (running) {

        }
        
        clickManager.Tick(&cManager);

        // Draw
        BeginDrawing();
            ClearBackground(BLACK);
            cManager.Draw();
            DrawText(clickManager.GetMouseStateName().c_str(), 200, 200, 30, WHITE);
            DrawText(std::to_string(clickManager.GetNumOfSelectedColliders()).c_str(), 200, 250, 30, WHITE);
            DrawText(std::to_string(GetFPS()).c_str(), 200, 300, 30, WHITE);
        EndDrawing();
    }
    CloseWindow();
}