#include "Collider.h"
#include "raylib.h"
#ifndef Solar_System_Simulator_UIVariable_H
#define Solar_System_Simulator_UIVariable_H

namespace Simulator {
    class UIVariable : public Collider {
        public:
            virtual void UpdateHitbox(Vector2 anchor, Vector2 defaultSize) = 0;
            virtual void Draw() = 0;

            virtual void Hover() {}
            virtual void UnHover() {}
            virtual bool StartClick() { return false; }
            virtual void EndClick() {}
            virtual void StartDrag() {}
            virtual void EndDrag() {}
            virtual void StartSelection() {}
            virtual void EndSelection() {}
            virtual bool Update(bool isDragging, Vector2 dragStartPos) { return false; }
    };
}

#endif