#include "Collidable.h"
#include <vector>

#ifndef Solar_System_Simulator_CollisionManager_H
#define Solar_System_Simulator_CollisionManager_H

namespace Simulator {
    class CollisionManager : public Collidable {
        protected:
            std::vector<Collidable*> colliders;
            float padding;
        public:
            const std::vector<Collidable*> getColliders() { return colliders; }
            const std::vector<CollisionManager*> getManagers();
            const std::vector<Collidable*> getNonManagers();

            CollisionManager(float padding): padding(padding) {}

            // The first argument should be a heap-allocated instance of Collidable; this class then handles memory management
            void AddElement(Collidable* collider);
            // The first argument should be a heap-allocated instance of Collidable; this class then handles memory management
            void AddElement(Collidable* collider, Vector2 loc, Vector2 size);
            void DeleteElement(Collidable* collider);

            virtual Collidable* Collide(Vector2 position, bool override = false);
            virtual void UpdateHitbox(Vector2 Anchor, Vector2 defaultSize);
            virtual void Draw();
    };
}

#endif