#pragma once

#include <cmath>
#include <string>

#include "Entity.h"
#include "EntityManager.h"
#include "MathUtil.h"
#include "SFML/Graphics/Color.hpp"
#include "SFML/Graphics/Text.hpp"
#include "ScoreComponent.h"
#include "SpriteComponent.h"
#include "System.h"
#include "WindowManager.h"

namespace ECSEngine {

template <typename... Components>
class ScoreSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("ScoreSystem");
        return name;
    }

    tSystemReturn Run(EngineView<Components...>* engine) override {
        EntityManager<Components...>& em = engine->GetCurrentEntityManager();
        WindowManager& wm = engine->GetCurrentWindowManager();

        Storage<std::pair<EntityID, ScoreComponent>>& scoreStore =
            em.template GetComponentStorage<ScoreComponent>();

        for (std::pair<EntityID, ScoreComponent>& pair : scoreStore) {
            ScoreComponent& scoreComp = pair.second;

            wm.DebugText("Press TAB to pause", 16, {724, 16}, sf::Color::White);
            if (scoreComp.displayLifetime > 0) {
                wm.DebugText(scoreComp.displayText, 32, {24, 80},
                             sf::Color(255, 255, 255, 255 * std::min(scoreComp.displayLifetime, 1.0f)));
                scoreComp.displayLifetime -= 1.0f / FRAMES_PER_SECOND;
            }

            int digitCount = sizeof(scoreComp.digitID) / sizeof(scoreComp.digitID[0]);
            for (int i = 0; i < digitCount; i++) {
                if (scoreComp.digitID[i] == NullEntity) {
                    scoreComp.digitID[i] = em.CreateEntity();
                }

                EntityID& digitID = scoreComp.digitID[i];

                int placeValue = int(std::pow(10, digitCount - i - 1));
                int digitValue = (scoreComp.score / placeValue) % 10;

                if (!em.template HasComponent<SpriteComponent>(digitID)) {
                    em.AddComponent(digitID, SpriteComponent{
                                                 .spriteID = scoreComp.digitSpriteID[0],
                                                 .depth = 200,
                                                 .worldSpace = false,
                                             });
                }

                SpriteComponent& spriteComp = em.template GetComponent<SpriteComponent>(digitID);
                spriteComp.spriteID = scoreComp.digitSpriteID[digitValue];
                spriteComp.transform =
                    Transform2D::Translation(scoreComp.offset + Point2D{i * scoreComp.spacing, 0});
            }
        }

        return kContinue;
    }
};

}  // namespace ECSEngine
