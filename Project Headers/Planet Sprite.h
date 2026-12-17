#include "Planet.h"
#include "UI/UI Bool.h"
// #include "TableCollisionManager.h"
#include <math.h>
#ifndef Solar_System_Simulator_PlanetSprite_H
#define Solar_System_Simulator_PlanetSprite_H

namespace Simulator {
    struct PlanetSprite/* : public UIExpander*/ {
        private:
            const Planet* linkedPlanet;
            Color color = GREEN;
            // TableCollisionManager settingsTable;
        public:
            Planet getPlanet() const { return *linkedPlanet; }
            void linkPlanet(const Planet* planet) { this->linkedPlanet = planet; }

            Color getColor() const { return color; };
            void setColor(Color newColor) { color = newColor; };

            float getSize() const { return std::cbrt((4 * (linkedPlanet->getMass() / linkedPlanet->getDensity())) / (3 * PI)); }

            PlanetSprite(const Planet* linkedPlanetRef, Color color)
                :linkedPlanet(linkedPlanetRef), color(color)/*, settingsTable(0), UIBool([this](){ return this->settingsTable.getVisible(); }, [this](bool val){ this->settingsTable.setVisible(val); })*/ {
            }

            virtual void UpdateHitbox(Vector2 anchor, Vector2 defaultSize) {}
            virtual void Draw() {}
    };
}

#endif