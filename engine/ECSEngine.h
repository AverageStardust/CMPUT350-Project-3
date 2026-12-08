#pragma once

#include <cstdlib>
#include <memory>

#include "CollisionComponent.h"
#include "EntityManager.h"
#include "InputManager.h"
#include "Keyboard.h"
#include "LocationComponent.h"
#include "MathUtil.h"
#include "Scene.h"
#include "ShaderManager.h"
#include "SoundManager.h"
#include "SpriteManager.h"
#include "SystemManager.h"
#include "WindowManager.h"
#include "FontData.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

namespace ECSEngine {

class GenericEngineView {
public:
    // shorthand for engine.GetScene()->GetWindowManager();
    virtual WindowManager& GetCurrentWindowManager() = 0;
    virtual SoundManager& GetSoundManager() = 0;
    virtual SpriteManager& GetSpriteManager() = 0;
    virtual InputManager& GetInputManager() = 0;
    virtual ShaderManager& GetShaderManager() = 0;
};

template <typename... Components>
class EngineView : public GenericEngineView {
public:
    // shorthand for engine.GetScene()->GetEntityManager();
    virtual EntityManager<Components...>& GetCurrentEntityManager() = 0;
    // shorthand for engine.GetScene()->GetSystemManager();
    virtual SystemManager<Components...>& GetCurrentSystemManager() = 0;

    virtual std::shared_ptr<SceneView<Components...>> GetScene() = 0;
    virtual std::shared_ptr<SceneView<Components...>> GetScene(int n) = 0;
    virtual std::shared_ptr<SceneView<Components...>> MakeScene() = 0;
    virtual void AddScene(std::shared_ptr<SceneView<Components...>> scene) = 0;

    virtual void AddPause() = 0;
};

template <typename... Components>
class ECSEngine : public EngineView<Components...> {
public:
    ECSEngine(unsigned int width, unsigned int height, const std::string& name)
        : mWindow(std::make_shared<sf::RenderWindow>(sf::VideoMode({width, height}), name)) {
            // load font
            mFont = std::make_shared<sf::Font>(sf::Font());
            if (!mFont->openFromMemory(_font, _font_len)) {
                fprintf(stderr, "WARNING: Font did not load.\n");
            }
        };
    ~ECSEngine() {};

    void Run() {
        while (mWindow->isOpen()) {
            // cleanup old objects
            mSoundManager.Cleanup();

            // add new scenes
            InitNewScenes();

            // process inputs
            mInputManager.update(mWindow);

            if (mInputManager.KeyJustPressed(Key::Grave)) {
                for (auto& scene : mScenes) {
                    scene->debug = true;
                }
            }

            // clear background
            mWindow->clear(sf::Color::Black);

            // Run scenes
            for (std::shared_ptr<SceneView<Components...>> scene : mScenes) {
                activeScene = scene;
                if (scene->DoOneFrame(this, scene == mScenes.back()) == kSceneDone) {
                    PopScene();
                }
            }

            // display window
            mWindow->display();

            if (mScenes.size() < 1) {
                mWindow->close();
            }
        }
    };

    SoundManager& GetSoundManager() override { return mSoundManager; }

    SpriteManager& GetSpriteManager() override { return mSpriteManager; }

    InputManager& GetInputManager() override { return mInputManager; }

    ShaderManager& GetShaderManager() override { return mShaderManager; }

    // shorthand for engine.GetScene()->GetEntityManager();
    EntityManager<Components...>& GetCurrentEntityManager() override {
        return activeScene->GetEntityManager();
    }
    // shorthand for engine.GetScene()->GetWindowManager();
    WindowManager& GetCurrentWindowManager() override { return activeScene->GetWindowManager(); }
    // shorthand for engine.GetScene()->GetSystemManager();
    SystemManager<Components...>& GetCurrentSystemManager() override {
        return activeScene->GetSystemManager();
    }

    std::shared_ptr<SceneView<Components...>> GetScene() override { return activeScene; }

    std::shared_ptr<SceneView<Components...>> GetScene(int n) override {
        if (n >= 0 && n < (int)mScenes.size()) {
            return mScenes[n];
        } else {
            return nullptr;
        }
    }

    std::shared_ptr<SceneView<Components...>> MakeScene() override {
        return std::make_shared<ECSScene<Components...>>(mWindow, mFont);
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
        if (mNewScenes.size() > 0) {
            mNewScenes.clear();
        }
    }

    std::shared_ptr<SceneView<Components...>> GetActive() { return activeScene; }

    void SetPause(std::shared_ptr<SceneView<Components...>> pause) { pauseScene = pause; }
    void PopPause() { mNewScenes.pop_back(); }
    void AddPause() { AddScene(pauseScene); }

private:
    std::shared_ptr<sf::Font> mFont;
    std::shared_ptr<sf::RenderWindow> mWindow;
    SpriteManager mSpriteManager;
    SoundManager mSoundManager;
    InputManager mInputManager;
    ShaderManager mShaderManager;

    std::vector<std::shared_ptr<SceneView<Components...>>> mScenes;
    std::vector<std::shared_ptr<SceneView<Components...>>> mNewScenes;

    std::shared_ptr<SceneView<Components...>> activeScene;
    std::shared_ptr<SceneView<Components...>> pauseScene;
};

}  // namespace ECSEngine
