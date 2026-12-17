#include "raylib.h"
#include <string>

#ifndef Solar_System_Simulator_Collider_H
#define Solar_System_Simulator_Collider_H

namespace Simulator {
    class Collider {
        protected:
            Rectangle hitBox;
            bool visible = true;
            bool freeMovement = false;
        public:
            Rectangle getHitbox() const { return hitBox; }
            void setHitbox(Rectangle hitBox) {
                this->hitBox = hitBox;
                freeMovement = true;
            }
            void moveHitbox(Vector2 newLoc) {
                hitBox.x = newLoc.x;
                hitBox.y = newLoc.y;
                freeMovement = true;
            }
            void disableFreeMovement() { freeMovement = false; }
            bool getfreeMovement() { return freeMovement; }

            bool getVisible() const { return visible; }
            void setVisible(bool visible) { this->visible = visible; }
            virtual bool IsHit(Vector2 testPosition) const {
                return (
                    visible
                    && testPosition.x >= hitBox.x
                    && testPosition.y >= hitBox.y
                    && testPosition.x <= hitBox.x + hitBox.width
                    && testPosition.y <= hitBox.y + hitBox.height
                );
            }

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