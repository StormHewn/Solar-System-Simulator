#include "ScatterCollisionManager.h"

#ifndef Solar_System_Simulator_UIExpander_H
#define Solar_System_Simulator_UIExpander_H

namespace Simulator {
    class UIExpander : public ScatterCollisionManager {
        private:
            Rectangle triggerHitBox;
            Rectangle collidersHitBox;
            bool expanded = false;
            bool subclicking = false;
        public:
            UIExpander(Vector2 triggerBoxSize) {
                triggerHitBox.width  = triggerBoxSize.x;
                triggerHitBox.height = triggerBoxSize.y;
            }

            virtual Collidable* Collide(Vector2 position, bool override = false);

            virtual bool IsHit(Vector2 testPosition) const;
            virtual void UpdateHitbox(Vector2 anchor, Vector2 defaultSize);
            virtual void Draw();

            virtual void Activate();
            virtual void Update();
            virtual std::string Deactivate(bool canceled);
            virtual bool IsActivated();
    };
}
#endif