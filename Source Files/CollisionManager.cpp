#include "CollisionManager.h"
#include "raymath.h"
using namespace Simulator;

const std::vector<CollisionManager*> CollisionManager::getManagers() {
    std::vector<CollisionManager*> returnVector;
    for (Collidable* collider : colliders) {
        CollisionManager* manager = dynamic_cast<CollisionManager*>(collider);
        if (manager != nullptr) {
            returnVector.push_back(manager);
        }
    }
    return returnVector;
}

const std::vector<Collidable*> CollisionManager::getNonManagers() {
    std::vector<Collidable*> returnVector;
    for (Collidable* collider : colliders) {
        CollisionManager* manager = dynamic_cast<CollisionManager*>(collider);
        if (manager == nullptr) {
            returnVector.push_back(collider);
        }
    }
    return returnVector;
}

void CollisionManager::AddElement(Collidable* collider) {
    colliders.push_back(collider);
}

void CollisionManager::DeleteElement(Collidable* collider) {
    for (auto it = colliders.begin(); it != colliders.end(); ++it) {
        if (*it == collider) {
            colliders.erase(it);
            delete collider;
            return;
        }
    }
}

Collidable* CollisionManager::Collide(Vector2 position, bool override) {
    if (IsHit(position) || override) {
        for (Collidable* collider : colliders) {
            CollisionManager* subManager = dynamic_cast<CollisionManager*>(collider);
            if (subManager == nullptr) {
                if (collider->IsHit(position)) {
                    return collider;
                }
            } else {
                return subManager->Collide(position);
            }
        }
        return nullptr;
    } else {
        return nullptr;
    }
}