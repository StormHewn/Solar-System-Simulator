#include "UI/UI Expander.h"
#include "raymath.h"
using namespace Simulator;

Collidable* UIExpander::Collide(Vector2 position, bool override) {
    if(Collidable::IsHit(position) || override) {
        Collidable* subCollision = CollisionManager::Collide(position, true);
        if (subCollision != nullptr) {
            return subCollision;
        } else if (IsHit(position)) {
            return this;
        }
    }
    return nullptr;
}

bool UIExpander::IsHit(Vector2 testPosition) const {
    return (
        testPosition.x >= triggerHitBox.x
        && testPosition.y >= triggerHitBox.y
        && testPosition.x <= triggerHitBox.x + triggerHitBox.width
        && testPosition.y <= triggerHitBox.y + triggerHitBox.height
    );
}

void UIExpander::UpdateHitbox(Vector2 anchor, Vector2 defaultSize) {
    triggerHitBox.x = anchor.x;
    triggerHitBox.y = anchor.y;
    ScatterCollisionManager::UpdateHitbox(anchor, defaultSize);
    Vector2 TopLeftCorner = {
        std::min(triggerHitBox.x, hitBox.x),
        std::min(triggerHitBox.y, hitBox.y)
    };
    Vector2 BottomRightCorner = {
        std::max(triggerHitBox.x + triggerHitBox.width , hitBox.x + hitBox.width ),
        std::max(triggerHitBox.y + triggerHitBox.height, hitBox.y + hitBox.height)
    };
    Vector2 size = Vector2Subtract(BottomRightCorner, TopLeftCorner);
    hitBox.x = anchor.x;
    hitBox.y = anchor.y;
    hitBox.width = size.x;
    hitBox.height = size.y;
}

void UIExpander::Draw() {
    if (expanded) {
        ScatterCollisionManager::Draw();
    }
    DrawRectangleRec(hitBox, ColorAlpha(YELLOW, 0.2));
    DrawRectangleRec(triggerHitBox, RED);
}

void UIExpander::Activate() {
    expanded = true;
}

void UIExpander::Update() {
    if (IsKeyDown(KEY_ESCAPE)) { Deactivate(true); return; }
    Vector2 mousePosition = GetMousePosition();
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Collidable* underMouse = Collide(mousePosition);
        if (underMouse == nullptr || underMouse == this) {
            Deactivate(false);
        } else {
            subclicking = true;
        }
    }
}

std::string UIExpander::Deactivate(bool canceled) {
    expanded = false;
    return "";
}

bool UIExpander::IsActivated() {
    if (subclicking) {
        subclicking = false;
        return false;
    }
    return expanded;
}