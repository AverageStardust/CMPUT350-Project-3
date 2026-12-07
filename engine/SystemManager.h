#pragma once

#include <iostream>
#include <vector>

#include "System.h"
#include "SpriteSystem.h"
// #include "ECSEngine.h"

namespace ECSEngine {

template <typename... Components>
class SystemManager {
public:
    bool Run(EngineView<Components...>* engine, bool isActive) {
        for (auto& system : mSystems) {
            if (isActive || typeid(*system) == typeid(SpriteSystem<Components...>)) {
                if (system->Run(engine) == kExit) {
                    return false;
                }
            }
        }
        return true;
    }
    void AddSystem(std::unique_ptr<System<Components...>>&& system) {
        mSystems.push_back(std::move(system));
    }
    void ClearSystems() { mSystems.clear(); }

private:
    std::vector<std::unique_ptr<System<Components...>>> mSystems;
};

}  // namespace ECSEngine
