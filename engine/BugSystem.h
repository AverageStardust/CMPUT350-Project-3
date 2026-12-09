#pragma once

#include <algorithm>
#include <string>

#include "BugComponent.h"
#include "EntityManager.h"
#include "InputComponent.h"
#include "LocationComponent.h"
#include "MathUtil.h"
#include "SpriteComponent.h"
#include "System.h"
#include "WindowManager.h"

namespace ECSEngine {

template <typename... Components>
class BugSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("BugSystem");
        return name;
    }

    tSystemReturn Run(EngineView<Components...>* engine) override {
        EntityManager<Components...>& em = engine->GetCurrentEntityManager();
        auto& bugStore = em.template GetComponentStorage<BugComponent>();
        auto& inputStore = em.template GetComponentStorage<InputComponent>();

        for (auto& bugPair : bugStore) {
            Entity<Components...>& entity = em.GetEntity(bugPair.first);

            if (entity.template HasComponent<LocationComponent>() &&
                entity.template HasComponent<MovementComponent>() &&
                entity.template HasComponent<SpriteComponent>()) {
                BugComponent& bugComp = bugPair.second;
                LocationComponent& locationComp =
                    em.template GetComponent<LocationComponent>(entity);
                MovementComponent& movementComp =
                    em.template GetComponent<MovementComponent>(entity);
                SpriteComponent& spriteComp = em.template GetComponent<SpriteComponent>(entity);

                bugComp.animationTime += 9.0f / FRAMES_PER_SECOND;

                if (bugComp.animationTime > 2.0) {
                    bugComp.animationTime -= 2.0;
                }

                if (bugComp.animationTime > 1.0) {
                    spriteComp.spriteID = bugComp.spriteID2;
                } else {
                    spriteComp.spriteID = bugComp.spriteID1;
                }

                // find flocking forces
                int seenSum = 0;
                Point2D sperationForce = {};
                Point2D cohesionForce = {};
                Point2D alignmentForce = {};

                for (auto& seenPair : bugStore) {
                    Entity<Components...>& seenEntity = em.GetEntity(seenPair.first);
                    if (seenEntity.template HasComponent<LocationComponent>() &&
                        seenEntity.template HasComponent<MovementComponent>()) {
                        LocationComponent& seenLocationComp =
                            em.template GetComponent<LocationComponent>(seenEntity);

                        float distance = seenLocationComp.loc.Distance(locationComp.loc);
                        if (distance < 256 &&
                            distance > 0.1) {  // distance > 0.1 to not let things explode
                            MovementComponent& seenMovementComp =
                                em.template GetComponent<MovementComponent>(seenEntity);

                            seenSum += 1;

                            sperationForce +=
                                (locationComp.loc - seenLocationComp.loc).Normalized() /
                                std::max(distance, 10.0f) * 450.0;
                            cohesionForce +=
                                (seenLocationComp.loc - locationComp.loc).Normalized() * 6.0;
                            alignmentForce += seenMovementComp.velocity.Normalized() * 2.5 +
                                              seenMovementComp.velocity * 0.015;
                        }
                    }
                }

                if (seenSum >= 1) {
                    sperationForce /= seenSum;
                    cohesionForce /= seenSum;
                    alignmentForce /= seenSum;
                }

                // find player attraction

                Point2D playerForce = {};
                 float playerDistance = 0;
                for (auto& inputPair : inputStore) {
                    Entity<Components...>& inputEntity = em.GetEntity(inputPair.first);
                    if (inputEntity.template HasComponent<LocationComponent>()) {
                        LocationComponent& inputLocationComp =
                            em.template GetComponent<LocationComponent>(inputEntity);
                        playerDistance = inputLocationComp.loc.Distance(locationComp.loc);
                        playerForce += (inputLocationComp.loc - locationComp.loc).Normalized() /
                                       std::clamp(playerDistance, 64.0f, 256.0f) * 700.0;
                    }
                }

                if (playerDistance < 400.0f) {
                    // prioritize flocking

                    // apply flocking forces
                    movementComp.velocity += sperationForce;
                    movementComp.velocity += cohesionForce;
                    movementComp.velocity += alignmentForce;

                    // apply player attraction
                    movementComp.velocity += playerForce.PairwiseMult({0.3, 1.0});
                } else {
                    // prioritize collection
                    //
                    // apply some flocking forces
                    movementComp.velocity += sperationForce;
                    movementComp.velocity += cohesionForce * 0.1;

                    // apply player attraction
                    movementComp.velocity += playerForce.PairwiseMult({1.0, 1.5});
                }

                // apply drag
                movementComp.velocity *= 0.98;
            }
        }

        return kContinue;
    }
};

}  // namespace ECSEngine
