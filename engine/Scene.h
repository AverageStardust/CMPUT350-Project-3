#pragma once

#include <cstdlib>

#include "CollisionComponent.h"
#include "EntityManager.h"
#include "InputManager.h"
#include "Keyboard.h"
#include "LocationComponent.h"
#include "MathUtil.h"
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SoundManager.h"
#include "SpriteManager.h"
#include "SystemManager.h"
#include "WindowManager.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

namespace ECSEngine {

enum tSceneReturn { kSceneContinue, kSceneDone };

class GenericSceneView {
public:
    virtual WindowManager& GetWindowManager() = 0;

    bool debug = false;
};

template <typename... Components>
class SceneView: public GenericSceneView {
public:
    virtual EntityManager<Components...>& GetEntityManager() = 0;
    virtual SystemManager<Components...>& GetSystemManager() = 0;

    virtual tSceneReturn DoOneFrame(EngineView<Components...>* engine, bool isActive) = 0;
};

template <typename... Components>
class ECSScene : public SceneView<Components...> {
public:
    ECSScene(std::shared_ptr<sf::RenderWindow> window, std::shared_ptr<sf::Font> font) : mWindowManager({window, font}) {};
    ~ECSScene() {};

    EntityManager<Components...>& GetEntityManager() override { return mEntityManager; }
    WindowManager& GetWindowManager() override { return mWindowManager; }
    SystemManager<Components...>& GetSystemManager() { return mSystemManager; }

    [[nodiscard]] tSceneReturn DoOneFrame(EngineView<Components...>* engine,
                                          bool isActive) override {
        if (mSystemManager.Run(engine, isActive) != kExit) {
            return kSceneDone;
        }

        std::shared_ptr<sf::RenderWindow> window = mWindowManager.GetWindow();

        if (this->debug) {
            DebugDraw();
        }

        mWindowManager.runtime += 1.0f / FRAMES_PER_SECOND;

        return kSceneContinue;
    }

private:
    template <typename... T>
    friend class ECSEngine;

    void DebugDraw() {
        // draw entities (temperary for testings)
        for (Entity entity : mEntityManager) {
            if (entity.template HasComponent<LocationComponent>() &&
                entity.template HasComponent<CollisionComponent>()) {
                LocationComponent& location =
                    mEntityManager.template GetComponent<LocationComponent>(entity);
                CollisionComponent& collision =
                    mEntityManager.template GetComponent<CollisionComponent>(entity);

                Rect rect = collision.localBounds + location.loc;

                mWindowManager.DebugFrameRect(rect, 255, 0, 0, 255);
                mWindowManager.DebugFrameRect(Rect{location.loc - 2, location.loc + 2}, 0, 255, 0,
                                              255);
            }
        }
    };

    EntityManager<Components...> mEntityManager;
    SystemManager<Components...> mSystemManager;
    WindowManager mWindowManager;
};

}  // namespace ECSEngine
