#include "Globals.h"
#include "raylib.h"
#include <vector>

bool startOfFrameFlag = false;
std::vector<char> keyQueue;

void SetStartOfFrameFlag() { startOfFrameFlag = true; }

std::vector<char> GetKeyQueue() {
    if (startOfFrameFlag) {
        startOfFrameFlag = false;
        keyQueue.clear();
        for (char nextChar = GetCharPressed(); nextChar != 0; nextChar = GetCharPressed()) {
            keyQueue.push_back(nextChar);

            nextChar = GetCharPressed();
        }
    }

    return keyQueue;
}