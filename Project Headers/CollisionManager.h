#include "Collider.h"
#include <vector>

#ifndef Solar_System_Simulator_CollisionManager_H
#define Solar_System_Simulator_CollisionManager_H

namespace Simulator {
    class CollisionManager : public Collider {
        protected:
            std::vector<Collider*> colliders;
            float padding;
        public:
            const std::vector<Collider*> getColliders() { return colliders; }
            const std::vector<CollisionManager*> getManagers();
            const std::vector<Collider*> getNonManagers();

            CollisionManager(float padding): padding(padding) {}

            // The first argument should be a heap-allocated instance of Collider; this class then handles memory management
            void AddElement(Collider* collider);
            // The first argument should be a heap-allocated instance of Collider; this class then handles memory management
            void AddElement(Collider* collider, Vector2 loc, Vector2 size);
            void DeleteElement(Collider* collider);

            virtual Collider* Collide(Vector2 position, bool override = false);
            virtual void UpdateHitbox(Vector2 Anchor, Vector2 defaultSize);
            virtual void Draw();
    };
}

#endif