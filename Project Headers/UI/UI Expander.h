#include "UI/UI Bool.h"
#include "CollisionManager.h"
using namespace Simulator;

#ifndef Solar_System_Simulator_UIExpander_H
#define Solar_System_Simulator_UIExpander_H

namespace Simulator {
    class UIExpander : public UIBool {
        private:
            CollisionManager* targetManager;
        public:
            UIExpander(CollisionManager* manager):
                UIBool([this](){ return this->targetManager->getVisible(); }, [this](bool val){ this->targetManager->setVisible(val); }),
                targetManager(manager) {
            }


    };
}

#endif