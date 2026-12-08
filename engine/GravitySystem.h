#pragma once

#include <string>

#include "CollisionComponent.h"
#include "EntityManager.h"
#include "LocationComponent.h"
#include "System.h"
#include "WindowManager.h"

namespace ECSEngine {

template <typename... Components>
class GravitySystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("GravitySystem");
        return name;
    }

    tSystemReturn Run(EngineView<Components...>* engine) override {
        EntityManager<Components...>& em = engine->GetCurrentEntityManager();
        auto& gravityStore = em.template GetComponentStorage<GravityComponent>();

        for (auto& gravityPair : gravityStore) {
            Entity<Components...>& entity = em.GetEntity(gravityPair.first);

            if (entity.template HasComponent<MovementComponent>()) {
                GravityComponent& gravityComp = gravityPair.second;
                MovementComponent& movementComp =
                    em.template GetComponent<MovementComponent>(entity);

                if (gravityComp.disabledTime > 0) {
                    gravityComp.disabledTime--;
                } else {
                    movementComp.velocity += gravityComp.acceleration / FRAMES_PER_SECOND;
                }
            }
        }

        return kContinue;
    }
};

}  // namespace ECSEngine
