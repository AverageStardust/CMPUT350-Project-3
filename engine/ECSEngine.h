#pragma once

#include <cstdlib>

#include "Scene.h"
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

    virtual std::shared_ptr<SceneView<Components...>> GetScene() = 0;
    virtual std::shared_ptr<SceneView<Components...>> MakeScene() = 0;
    virtual void AddScene(std::shared_ptr<SceneView<Components...>> scene) = 0;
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

            // add new scenes
            for (std::shared_ptr<SceneView<Components...>> scene : mNewScenes) {
                mScenes.push_back(scene);
            }
            mNewScenes.clear();

            // run scenes
            for (std::shared_ptr<SceneView<Components...>> scene : mScenes) {
                if (scene->DoOneFrame(this) == kSceneDone) { window->close(); }
            }

            // display window
            window->display();
        }
    };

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
    WindowManager mWindowManager;
    InputManager mInputManager;
    std::vector<std::shared_ptr<SceneView<Components...>>> mScenes;
    std::vector<std::shared_ptr<SceneView<Components...>>> mNewScenes;
};

}  // namespace ECSEngine
