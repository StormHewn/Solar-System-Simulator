#include "Collider.h"
#include "CollisionManager.h"
#include "raymath.h"
#include <vector>
using namespace Simulator;

#ifndef Solar_System_Simulator_UIManager_H
#define Solar_System_Simulator_UIManager_H

namespace Simulator {
    class UIManager {
        private:
            enum UIMouseState {
                Roaming = 0,
                Clicking,
                Dragging
            };
            
            class SelectionInfo {
                private:
                std::vector<Collider*> Selection;
                
                public:
                std::vector<Collider*> GetSelection() { return Selection; }
                
                void SelectCollider(Collider* collider);
                void DeselectCollider(Collider* collider);
                void ToggleSelection(Collider* collider);
                void DeselectAllColliders();
            };
        
            float DragThreshold;
            Collider* HoveredCollider;
            Vector2 MouseDownPosition;
            SelectionInfo SelectionState;
            UIMouseState MouseState;
            bool IsDragging;
        
        public:
            std::string GetMouseStateName() {
                switch (MouseState) {
                    case Roaming : return "Roaming" ;
                    case Clicking: return "Clicking";
                    case Dragging: return "Dragging";
                    default: throw;
                }
            }
            int GetNumOfSelectedColliders() {
                return SelectionState.GetSelection().size();
            }

            UIManager(float dragThreshold): DragThreshold(dragThreshold) {}

            void Tick(CollisionManager* MasterCManager);
    };
}

#endif