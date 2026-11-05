#include "CollisionManager.h"
#include <vector>
#include <set>

#ifndef Solar_System_Simulator_TableCollisionManager_H
#define Solar_System_Simulator_TableCollisionManager_H

namespace Simulator {
    class TableCollisionManager : public CollisionManager {
        private:
            float padding;
        public:
            TableCollisionManager(float padding): padding(padding) {}

            Collidable* Collide(Vector2 position, bool override = false);

            void UpdateHitbox(Vector2 Anchor, Vector2 defaultSize);
            void Draw();
    };
}

#endif