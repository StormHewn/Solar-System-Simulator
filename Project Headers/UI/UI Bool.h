#include "UI/UI Variable.h"
#include "raylib.h"
#include <functional>
#define UIBGetter (*getter)
#define UIBSetter (*setter)
#ifndef Solar_System_Simulator_UIBool_H
#define Solar_System_Simulator_UIBool_H

namespace Simulator {
    class UIBool : public UIVariable {
        protected:
            std::function<bool()>* getter;
            std::function<void(bool)>* setter;
            bool storedInHeap = false;
            float brightnessShift = 0;
        public:
            std::function<bool(void)>* getGetter() { return getter; }
            std::function<void(bool)>* getSetter() { return setter; }

            UIBool(std::function<bool()>* getter, std::function<void(bool)>* setter):
            getter(getter), setter(setter) {}
            UIBool(std::function<bool()> getter, std::function<void(bool)> setter) {
                this->getter = new std::function<bool(void)>(getter);
                this->setter = new std::function<void(bool)>(setter);
                storedInHeap = true;
            }

            ~UIBool() {
                if (storedInHeap) {
                    delete getter;
                    delete setter;
                }
            }

            bool GetValue() { return UIBGetter(); }
            void SetValue(bool value) { UIBSetter(value); }
            void ToggleValue() { UIBSetter(!UIBGetter()); }

            virtual void UpdateHitbox(Vector2 anchor, Vector2 defaultSize);
            virtual void Draw();

            virtual void Hover() { brightnessShift = 0.5; }
            virtual void UnHover() { brightnessShift = 0; }
            virtual bool StartClick() { brightnessShift = -0.2; return false; }
            virtual void EndClick() { ToggleValue(); brightnessShift = 0.5; }
            virtual void StartDrag() {}
            virtual void EndDrag() {}
            virtual void StartSelection() {}
            virtual void EndSelection() {}
            virtual bool Update(bool isDragging, Vector2 dragStartPos) { return false; }
    };
}

#endif