#pragma once

#include <cstdlib>

#include "CollisionComponent.h"
#include "EntityManager.h"
#include "InputManager.h"
#include "Keyboard.h"
#include "LocationComponent.h"
#include "MathUtil.h"
#include "SoundManager.h"
#include "SpriteManager.h"
#include "SystemManager.h"
#include "WindowManager.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

namespace ECSEngine {

template <typename... Components>
class EngineView {
public:
    virtual WindowManager& GetWindowManager() = 0;
    virtual InputManager& GetInputManager() = 0;
};

template <typename... Components>
class ECSEngine : public EngineView<Components...> {
public:
    ECSEngine(unsigned int width, unsigned int height, const std::string& name)
        : mWindowManager(width, height, name) {};
    ~ECSEngine() {};

    void Run() {
        std::shared_ptr<sf::RenderWindow> window = mWindowManager.GetWindow();

        while (window->isOpen()) {
            // clear background
            window->clear(sf::Color::Black);

            // run scenes
            for (SceneView scene : mScenes) {
                if (scene.DoOneFrame(this) == kSceneDone) { window->close(); }
            }

            // display window
            window->display();
        }
    };

    SoundManager& GetSoundManager() override { return mSoundManager; }

    SpriteManager& GetSpriteManager() override { return mSpriteManager; }

    WindowManager& GetWindowManager() override { return mWindowManager; }

    InputManager& GetInputManager() override { return mInputManager; }


    std::shared_ptr<SceneView<Components...>> GetScene() override { return mScenes.back(); }

	std::shared_ptr<SceneView<Components...>> MakeScene() override
	{
		auto ptr = new ECSScene<Components...>(mWindowManager, mInputManager);
		return std::shared_ptr<ECSScene<Components...>>(ptr);
	}

	void AddScene(std::shared_ptr<SceneView<Components...>> scene) override { mNewScenes.push_back(scene); }

	void PopScene() { mScenes.pop_back(); }


private:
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

    WindowManager mWindowManager;
    InputManager mInputManager;
    std::vector<ECSScene> mScenes;
};

}  // namespace ECSEngine
