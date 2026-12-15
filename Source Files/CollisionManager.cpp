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

void CollisionManager::AddElement(Collidable* collider, Vector2 loc, Vector2 size) {
    AddElement(collider);
    Rectangle newColliderHitbox;
    newColliderHitbox.x = loc.x;
    newColliderHitbox.y = loc.y;
    newColliderHitbox.width  = size.x;
    newColliderHitbox.height = size.y;
    collider->setHitbox(newColliderHitbox);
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
    if ((IsHit(position) || override) && visible) {
        for (Collidable* collider : colliders) {
            CollisionManager* subManager = dynamic_cast<CollisionManager*>(collider);
            if (subManager == nullptr) {
                if (collider->IsHit(position)) {
                    return collider;
                }
            } else {
                Collidable* subCollision = subManager->Collide(position);
                if (subCollision != nullptr) {
                    return subCollision;
                }
            }
        }
        return nullptr;
    } else {
        return nullptr;
    }
}

void CollisionManager::UpdateHitbox(Vector2 anchor, Vector2 defaultSize) {
    Vector2 Minimums = { INFINITY,  INFINITY};
    Vector2 Maximums = {-INFINITY, -INFINITY};
    Vector2 runningAnchor = Vector2Add(anchor, {padding, padding});
    float maxSize = 0;
    for (Collidable* collider : colliders) {
        collider->UpdateHitbox(runningAnchor, defaultSize);
        Rectangle colliderHitBox = collider->getHitbox();
        Vector2 TopLeftCorner = {colliderHitBox.x, colliderHitBox.y};
        Vector2 BottomRightCorner = {colliderHitBox.x + colliderHitBox.width, colliderHitBox.y + colliderHitBox.height};
        if (TopLeftCorner.x < Minimums.x) Minimums.x = TopLeftCorner.x;
        if (TopLeftCorner.y < Minimums.y) Minimums.y = TopLeftCorner.y;
        if (BottomRightCorner.x > Maximums.x) Maximums.x = BottomRightCorner.x;
        if (BottomRightCorner.y > Maximums.y) Maximums.y = BottomRightCorner.y;
        if (!collider->getfreeMovement()) {
            runningAnchor.y += colliderHitBox.height + padding;
            maxSize = std::max(maxSize, colliderHitBox.width + 2*padding);
        }
    }
    hitBox.x = Minimums.x;
    hitBox.y = Minimums.y;
    hitBox.width = Maximums.x - Minimums.x;
    hitBox.height = Maximums.y - Minimums.y;
}

void CollisionManager::Draw() {
    if (visible) {
        DrawRectangleRec(hitBox, GREEN);
        for (Collidable* collider : colliders) {
            collider->Draw();
        }
    }
}