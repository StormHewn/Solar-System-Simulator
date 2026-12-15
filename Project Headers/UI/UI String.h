#include "Collidable.h"
#include "raylib.h"
#include <functional>
#define UISGetter (*getter)
#define UISSetter (*setter)
#ifndef Solar_System_Simulator_UIString_H
#define Solar_System_Simulator_UIString_H

namespace Simulator {
    class UIString : public Collidable {
        private:
            std::function<std::string(void)>* getter;
            std::function<void(std::string)>* setter;
            bool storedInHeap = false;
            int pointerLocBefore = 0;
            bool forcePointerRender = false;
            int selectionAnchor = -1;
            int displayOffset = 0;
            bool isMouseSelecting = false;
            float brightnessShift = 0;
            bool isActive = false;
            std::string oldString = "";

            int ProbeLocation(Vector2 position);
            void DeleteSelection();
            void CopySelection();
            void CutSelection();
            void Paste();
            void MoveOrSelect(int newPointerLoc);
            void UpdatePointerLocAndDisplayOffset(int newPointerLoc);
        public:
            std::function<std::string(void)>* getGetter() { return getter; }
            std::function<void(std::string)>* getSetter() { return setter; }


            UIString(std::function<std::string()>* getter, std::function<void(std::string)>* setter):
            getter(getter), setter(setter) {}
            UIString(std::function<std::string()> getter, std::function<void(std::string)> setter) {
                this->getter = new std::function<std::string(void)>(getter);
                this->setter = new std::function<void(std::string)>(setter);
                storedInHeap = true;
            }

            ~UIString() {
                if (storedInHeap) {
                    delete getter;
                    delete setter;
                }
            }

            void UpdateHitbox(Vector2 anchor, Vector2 defaultSize);
            void Draw();

            void Hover() { brightnessShift = 0.5; }
            void UnHover() { brightnessShift = 0; }
            void StartClick() { brightnessShift = -0.2; }
            void Activate() {
                isActive = true;
                UpdatePointerLocAndDisplayOffset(ProbeLocation(GetMousePosition()));
                oldString = UISGetter();
            }
            void Update();
            std::string Deactivate(bool canceled){
                UpdatePointerLocAndDisplayOffset(0);
                forcePointerRender = false;
                selectionAnchor = -1;
                displayOffset = 0;
                isMouseSelecting = false;
                brightnessShift = 0;
                isActive = false;
                if (canceled) { UISSetter(oldString); }
                oldString = "";
                return "";
            }
            bool IsActivated() {return isActive;}
    };
}

#endif