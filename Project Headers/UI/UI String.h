#include "Collider.h"
#include "raylib.h"
#include <functional>
#define UISGetter (*getter)
#define UISSetter (*setter)
#ifndef Solar_System_Simulator_UIString_H
#define Solar_System_Simulator_UIString_H

namespace Simulator {
    class UIString : public Collider {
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
            bool isSelected = false;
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
            bool StartClick() { brightnessShift = -0.2; return true; }
            void EndClick() {}
            virtual void StartDrag() {}
            virtual void EndDrag() {}
            virtual void StartSelection() { isSelected = true; oldString = UISGetter(); }
            virtual void EndSelection() {
                UpdatePointerLocAndDisplayOffset(0);
                forcePointerRender = false;
                selectionAnchor = -1;
                displayOffset = 0;
                isMouseSelecting = false;
                brightnessShift = 0;
                isSelected = false;
                oldString = "f";
            }
            bool Update(bool isDragging, Vector2 dragStartPos);
    };
}

#endif