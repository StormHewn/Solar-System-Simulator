#include "TableCollisionManager.h"
#include "raymath.h"
using namespace Simulator;

void TableCollisionManager::UpdateHitbox(Vector2 anchor, Vector2 defaultSize) {
    Vector2 runningAnchor = Vector2Add(anchor, {padding, padding});
    float maxSize = 0;
    for (Collidable* collider : colliders) {
        collider->UpdateHitbox(runningAnchor, defaultSize);
        Rectangle colliderHitBox = collider->getHitbox();
        runningAnchor.y += colliderHitBox.height + padding;
        maxSize = std::max(maxSize, colliderHitBox.width + 2*padding);
    }
    hitBox.x = anchor.x;
    hitBox.y = anchor.y;
    hitBox.width = maxSize;
    hitBox.height = runningAnchor.y - anchor.y;
}

void TableCollisionManager::Draw() {
    DrawRectangleRec(hitBox, GREEN);
    for (Collidable* collider : colliders) {
        collider->Draw();
    }
}