// #include "LooseCollisionManager.h"
// #include "raymath.h"
// using namespace Simulator;

// void LooseCollisionManager::AddElement(Collidable* collider, Vector2 defaultSize) {
//     CollisionManager::AddElement(collider);
//     transformData.push_back({loc, defaultSize});
// }
// void LooseCollisionManager::DeleteElement(Collidable* collider) {
//     for (int i = 0; i < colliders.size(); i++) {
//         if (colliders.at(i) = collider) {
//             colliders.erase(colliders.begin() + i);
//             transformData.erase(transformData.begin() + i);
//             delete collider;
//             return;
//         }
//     }
// }

// void LooseCollisionManager::UpdateHitbox(Vector2 anchor, Vector2 defaultSize) {
//     Vector2 Minimums = { INFINITY,  INFINITY};
//     Vector2 Maximums = {-INFINITY, -INFINITY};
//     for (int i = 0; i < colliders.size(); i++) {
//         std::pair<Vector2, Vector2> transformDatum = transformData.at(i);
//         colliders.at(i)->UpdateHitbox(Vector2Add(transformDatum.first, anchor), transformDatum.second);
//         Rectangle colliderHitBox = colliders.at(i)->getHitbox();
//         Vector2 TopLeftCorner = {colliderHitBox.x, colliderHitBox.y};
//         Vector2 BottomRightCorner = {colliderHitBox.x + colliderHitBox.width, colliderHitBox.y + colliderHitBox.height};
//         if (TopLeftCorner.x < Minimums.x) Minimums.x = TopLeftCorner.x;
//         if (TopLeftCorner.y < Minimums.y) Minimums.y = TopLeftCorner.y;
//         if (BottomRightCorner.x > Maximums.x) Maximums.x = BottomRightCorner.x;
//         if (BottomRightCorner.y > Maximums.y) Maximums.y = BottomRightCorner.y;
//     }
//     hitBox.x = Minimums.x;
//     hitBox.y = Minimums.y;
//     hitBox.width = Maximums.x - Minimums.x;
//     hitBox.height = Maximums.y - Minimums.y;
// }

// void LooseCollisionManager::Draw() {
//     if (visible) {
//         // DrawRectangleRec(hitBox, ColorAlpha(ORANGE, 0.5));
//         for (Collidable* collider : colliders) {
//             collider->Draw();
//         }
//     }
// }