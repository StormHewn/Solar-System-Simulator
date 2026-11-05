#include "Collidable.h"
#include <vector>

#ifndef Solar_System_Simulator_CollisionManager_H
#define Solar_System_Simulator_CollisionManager_H

namespace Simulator {
    class CollisionManager : public Collidable {
        protected:
            std::vector<Collidable*> colliders;
        public:
            const std::vector<Collidable*> getColliders() { return colliders; }
            const std::vector<CollisionManager*> getManagers();
            const std::vector<Collidable*> getNonManagers();

            void AddElement(Collidable* collider);
            void DeleteElement(Collidable* collider);

            virtual Collidable* Collide(Vector2 position, bool override = false);

            virtual void UpdateHitbox(Vector2 Anchor, Vector2 defaultSize) = 0;
            virtual void Draw() = 0;
    };
}

#endif