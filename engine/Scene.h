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

enum tSceneReturn {
	kSceneContinue, kSceneDone
};

template <typename... Components>
class SceneView {
public:
	virtual SoundManager& GetSoundManager() = 0;
	virtual SpriteManager& GetSpriteManager() = 0;
	virtual EntityManager<Components...> &GetEntityManager() = 0;
	virtual WindowManager &GetWindowManager() = 0;
	virtual SystemManager<Components...> &GetSystemManager() = 0;
	virtual InputManager& GetInputManager() = 0;

	virtual tSceneReturn DoOneFrame(EngineView<Components...> *engine) = 0;
};

template <typename... Components>
class ECSScene : public SceneView<Components...>
{
public:
	ECSScene(WindowManager window, InputManager input) : mWindowManager(window), mInputManager(input) {};
    ~ECSScene() {};

	SoundManager& GetSoundManager() override { return mSoundManager; }

    SpriteManager& GetSpriteManager() override { return mSpriteManager; }

    EntityManager<Components...>& GetEntityManager() override { return mEntityManager; }

    WindowManager& GetWindowManager() override { return mWindowManager; }

    SystemManager<Components...>& GetSystemManager() { return mSystemManager; }

    InputManager& GetInputManager() override { return mInputManager; }


	[[nodiscard]] tSceneReturn DoOneFrame(EngineView<Components...> *engine) override
	{
		if (mSystemManager.Run(engine, this) == kExit)
			return kSceneDone;

		// cleanup old objects
		mSoundManager.Cleanup();

		std::shared_ptr<sf::RenderWindow> window = mWindowManager.GetWindow();

		mInputManager.update(window);
		if (mInputManager.KeyJustPressed(Key::Grave)) {
			debug = !debug;
		}

		// clear background
		window->clear(sf::Color::Black);

		// run systems
		if (!mSystemManager.Run(engine)) {
			return kSceneDone;
		}

		if (debug) {
			DebugDraw();
		}

		return kSceneContinue;
	}
	
private:
	template <typename... T>
	friend class ECSEngine;
	ECSScene(WindowManager &windowManager) :mWindowManager(windowManager.GetWindow()) {}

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
	SpriteManager mSpriteManager;
    SoundManager mSoundManager;
	WindowManager mWindowManager;
	InputManager mInputManager;

	bool debug = false;
};

} // namespace ECSEngine
