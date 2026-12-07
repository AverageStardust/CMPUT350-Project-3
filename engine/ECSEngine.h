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
    virtual SoundManager& GetSoundManager() = 0;
	virtual SpriteManager& GetSpriteManager() = 0;
    virtual InputManager& GetInputManager() = 0;
    virtual EntityManager<Components...> &GetEntityManager() = 0;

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

            // cleanup old objects
		    mSoundManager.Cleanup();

            // process inputs
            mInputManager.update(window);

            // clear background
            window->clear(sf::Color::Black);

            // add new scenes
            InitNewScenes();

            // Run scenes
            bool isCurScene = false;
            for (std::shared_ptr<SceneView<Components...>> scene : mScenes) {
                activeScene = scene;
                if (scene == GetScene()) { isCurScene = true; }
                if (scene->DoOneFrame(this, isCurScene) == kSceneDone) {
                    PopScene();
                    if (mScenes.size() < 1) { window->close(); }
                }
            }

            // display window
            window->display();
        }
    };

    WindowManager& GetWindowManager() override { return mWindowManager; }

    SoundManager& GetSoundManager() override { return mSoundManager; }

    SpriteManager& GetSpriteManager() override { return mSpriteManager; }

    InputManager& GetInputManager() override { return mInputManager; }

    // Here so that system code doesn't need to be fully rewritten
    // Note that this 
    EntityManager<Components...>& GetEntityManager() override { return activeScene->GetEntityManager(); } 


    std::shared_ptr<SceneView<Components...>> GetScene() override { return mScenes.back(); }

	std::shared_ptr<SceneView<Components...>> MakeScene() override
	{
		auto ptr = new ECSScene<Components...>(mWindowManager, mInputManager);
		return std::shared_ptr<ECSScene<Components...>>(ptr);
	}

	void AddScene(std::shared_ptr<SceneView<Components...>> scene) override {
        mNewScenes.push_back(scene);
        activeScene = scene;
    }

	void PopScene() { mScenes.pop_back(); }

    void InitNewScenes() {
        for (std::shared_ptr<SceneView<Components...>> newScene : mNewScenes) {
                mScenes.push_back(newScene);
            }
            if (mNewScenes.size() > 0) { mNewScenes.clear(); }
    }

    std::shared_ptr<SceneView<Components...>> GetActive() { return activeScene; }

private:
    WindowManager mWindowManager;
    SpriteManager mSpriteManager;
    SoundManager mSoundManager;
    InputManager mInputManager;
    std::vector<std::shared_ptr<SceneView<Components...>>> mScenes;
    std::vector<std::shared_ptr<SceneView<Components...>>> mNewScenes;

    std::shared_ptr<SceneView<Components...>> activeScene;
};

}  // namespace ECSEngine
