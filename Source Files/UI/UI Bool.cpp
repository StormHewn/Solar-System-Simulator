#include "UI/UI Bool.h"
using namespace Simulator;

void UIBool::UpdateHitbox(Vector2 anchor, Vector2 defaultSize) {
    hitBox.x = anchor.x;
    hitBox.y = anchor.y;
    hitBox.width = defaultSize.y;
    hitBox.height = defaultSize.y;
}

void UIBool::Draw() {
    Color boxColor = (getter() ? BLUE : GRAY);
    boxColor = ColorBrightness(boxColor, brightnessShift);
    DrawRectangleRec(hitBox, boxColor);
}