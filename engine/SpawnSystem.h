#pragma once

#include <string>

#include "BugSystem.h"
#include "CollisionComponent.h"
#include "EntityManager.h"
#include "InputComponent.h"
#include "LocationComponent.h"
#include "MathUtil.h"
#include "SpawnComponent.h"
#include "SpriteComponent.h"
#include "System.h"

namespace ECSEngine {

template <typename... Components>
class SpawnSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("SpawnSystem");
        return name;
    }

    tSystemReturn Run(EngineView<Components...>* engine) override {
        EntityManager<Components...>& em = engine->GetCurrentEntityManager();
        auto& spawnStore = em.template GetComponentStorage<SpawnComponent>();
        auto& inputStore = em.template GetComponentStorage<InputComponent>();

        for (auto& spawnPair : spawnStore) {
            Entity<Components...>& entity = em.GetEntity(spawnPair.first);
            if (entity.template HasComponent<LocationComponent>()) {
                SpawnComponent& spawnComp = spawnPair.second;
                LocationComponent& locationComp =
                    em.template GetComponent<LocationComponent>(entity);

                bool enabled = false;

                for (auto& inputPair : inputStore) {
                    if (em.template HasComponent<LocationComponent>(inputPair.first)) {
                        LocationComponent& playerLocationComp =
                            em.template GetComponent<LocationComponent>(inputPair.first);
                        float distance = locationComp.loc.Distance(playerLocationComp.loc);
                        if (distance < spawnComp.spawnRange) enabled = true;
                    }
                }

                if (!enabled) continue;

                if (spawnComp.totalSpawns > 0) {
                    if (spawnComp.timeToNextSpawn > 0) {
                        spawnComp.timeToNextSpawn -= 1;
                    } else {
                        spawnComp.timeToNextSpawn = spawnComp.timeBetweenSpawns;
                        spawnComp.totalSpawns -= 1;

                        EntityID spawnedID = em.CreateEntity();

                        // Add basic components
                        Point2D spawnLocation =
                            locationComp.loc + Point2D{32, -8 - spawnComp.spawnSize.y / 2};
                        em.AddComponent(spawnedID, LocationComponent{.loc = spawnLocation});

                        em.AddComponent(spawnedID,
                                        SpriteComponent{.spriteID = spawnComp.spawnSpriteID1,
                                                        .shaderID = spawnComp.spawnShaderID,
                                                        .transform = Transform2D::Translation(
                                                            spawnComp.spawnSize / -2) * Transform2D::Scale({0.6, 0.6}),
                                                        .worldSpace = true});

                        em.AddComponent(spawnedID,
                                        BugComponent{.spriteID1 = spawnComp.spawnSpriteID1,
                                                     .spriteID2 = spawnComp.spawnSpriteID2});

                        em.AddComponent(spawnedID, CollisionComponent{
                                                       .isCollectable = true,
                                                       .localBounds = {spawnComp.spawnSize / -2,
                                                                       spawnComp.spawnSize / 2}});

                        em.AddComponent(spawnedID,
                                        MovementComponent{.velocity = Point2D((rand() % 256) - 128,
                                                                              -(rand() % 128))});
                    }
                }
            }
        }

        return kContinue;
    }
};

}  // namespace ECSEngine
