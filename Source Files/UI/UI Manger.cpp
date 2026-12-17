#include "UI/UI Manager.h"
using namespace Simulator;

void UIManager::Tick(CollisionManager* MasterCManager) {
    switch (MouseState) {
        case Roaming: {
            Collider* temp = MasterCManager->Collide(GetMousePosition());
            if (HoveredCollider != temp) {
                if (HoveredCollider != nullptr) { HoveredCollider->UnHover(); }
                HoveredCollider = temp;
                if (HoveredCollider != nullptr) { HoveredCollider->Hover(); }
            }

            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                if (HoveredCollider == nullptr) {
                    SelectionState.DeselectAllColliders();
                } else {
                    if (!IsKeyDown(KEY_LEFT_CONTROL)) {
                        SelectionState.DeselectAllColliders();
                    }
                    bool shouldSelect = HoveredCollider->StartClick(); // Prep for clicking or dragging; return true if selection is applicable
                    if (shouldSelect) {
                        SelectionState.SelectCollider(HoveredCollider);
                    }
                    MouseDownPosition = GetMousePosition();
                    MouseState = Clicking;
                    break;
                }
            }
            break;
        }

        case Clicking: {
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                HoveredCollider->EndClick(); // Do clicking action
                MouseState = Roaming;
                break;
            }

            if (Vector2Distance(GetMousePosition(), MouseDownPosition) > DragThreshold) {
                for (Collider* i : SelectionState.GetSelection()) {
                    i->StartDrag();
                }
                IsDragging = true;
                MouseState = Dragging;
                break;
            }
            break;
        }

        case Dragging: {
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                for (Collider* i : SelectionState.GetSelection()) {
                    i->EndDrag();
                }
                MouseState = Roaming;
                break;
            }
            break;
        }
    }

    for (Collider* i : SelectionState.GetSelection()) {
        bool shouldDeslect = i->Update(IsDragging, MouseDownPosition);
        if (shouldDeslect) {
            SelectionState.DeselectCollider(i);
        }
    }
}
void UIManager::SelectionInfo::SelectCollider(Collider* collider) {
    for (auto it = Selection.begin(); it != Selection.end(); ++it) {
        if (*it == collider) {
            return;
        }
    }
    Selection.push_back(collider);
    collider->StartSelection();
}
void UIManager::SelectionInfo::DeselectCollider(Collider* collider) {
    for (auto it = Selection.begin(); it != Selection.end(); ++it) {
        if (*it == collider) {
            (*it)->EndSelection();
            Selection.erase(it);
            return;
        }
    }
}
void UIManager::SelectionInfo::ToggleSelection(Collider* collider) {
    bool foundCollider = false;
    for (auto it = Selection.begin(); it != Selection.end(); ++it) {
        if (*it == collider) {
            (*it)->EndSelection();
            Selection.erase(it);
            return;
        }
    }
    if (!foundCollider) {
        Selection.push_back(collider);
        collider->StartSelection();
    }
}
void UIManager::SelectionInfo::DeselectAllColliders() {
    for (auto it = Selection.begin(); it != Selection.end(); ++it) {
        (*it)->EndSelection();
    }
    Selection.clear();
}
