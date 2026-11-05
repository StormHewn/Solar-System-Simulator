#include "CollisionManager.h"
#include <vector>
#include <set>

#ifndef Solar_System_Simulator_ScatterCollisionManager_H
#define Solar_System_Simulator_ScatterCollisionManager_H

namespace Simulator {
    class ScatterCollisionManager : public CollisionManager {
        private:
            std::vector<std::pair<Vector2, Vector2>> transformData;
        public:
            void AddElement(Collidable* collider, Vector2 loc, Vector2 defaultSize);
            void DeleteElement(Collidable* collider);

            void UpdateHitbox(Vector2 Anchor, Vector2 defaultSize);
            void Draw();
    };
}

#endif