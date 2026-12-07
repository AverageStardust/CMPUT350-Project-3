#pragma once

#include <string>
#include <memory>

namespace ECSEngine {

enum tSystemReturn { kContinue, kExit };

template <typename... Components>
class EngineView;

template <typename... Components>
class System {
public:
    virtual ~System() = default;
    virtual tSystemReturn Run(EngineView<Components...>* engine) = 0;
    virtual const std::string& GetName() const = 0;
};

}  // namespace ECSEngine