#include "Engine.h"
#include "Planet.h"
#include "Sim History.h"
#include "Playback Renderer.h"
#include "UI/UI Bool.h"
#include "raylib.h"
#include "raymath.h"
using namespace Simulator;

#ifndef Solar_System_Simulator_Game_H
#define Solar_System_Simulator_Game_H

namespace Simulator {
    class Game {
        enum GameWaitingState {
            Waiting = 0,
            Hovering,
            Clicking,
            Dragging,
            Updating
        };
        static const char* GetWaitingStateString(GameWaitingState state) {
            switch (state) {
                case Waiting: return "Waiting";
                case Hovering: return "Hovering";
                case Clicking: return "Clicking";
                case Dragging: return "Dragging";
                case Updating: return "Updating";
                default: throw;
            }
        }
        public:
            static void GameLoop();
    };
}

#endif