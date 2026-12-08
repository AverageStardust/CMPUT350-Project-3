#include "main.h"

#include <memory>

#include "CameraComponent.h"
#include "ECSEngine.h"
#include "Entity.h"
#include "MathUtil.h"
#include "ScoreComponent.h"
#include "SoundManager.h"
#include "loadMap.h"
#include "resource.h"

int main(int argc, char* argv[]) {
    srand(time(0));
    setupResources(argc, argv);

    // Set up engine with scenes
    Engine engine(1024, 768, "ECS Engine");

    // add background layers
    engine.AddScene(engine.MakeScene());
    std::shared_ptr<ECSEngine::GenericSceneView> backgroundScene1 = engine.GetScene();
    LoadMap(engine, resourcePath("farSky.map"));
    engine.GetCurrentSystemManager().AddSystem(
        std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());

    engine.AddScene(engine.MakeScene());
    std::shared_ptr<ECSEngine::GenericSceneView> backgroundScene2 = engine.GetScene();
    LoadMap(engine, resourcePath("sky.map"));
    engine.GetCurrentSystemManager().AddSystem(
        std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());

    engine.AddScene(engine.MakeScene());

    // Load sounds
    auto& som = engine.GetSoundManager();
    ECSEngine::SoundID footstepSound = som.RegisterSound(resourcePath("footstep_grass_003.ogg"));
    ECSEngine::SoundID landingSound = som.RegisterSound(resourcePath("footstep_snow_001.ogg"));
    ECSEngine::SoundID jumpSound = som.RegisterSound(resourcePath("sfx_jump.ogg"));
    ECSEngine::SoundID jumpHighSound = som.RegisterSound(resourcePath("sfx_jump-high.ogg"));
    ECSEngine::SoundID dashSound = som.RegisterSound(resourcePath("laserLarge_000.ogg"));

    // Managers
    auto& em = engine.GetCurrentEntityManager();
    auto& sp = engine.GetSpriteManager();

    // Load maps
    ECSEngine::SpriteID spawnerSprite = sp.RegisterSprite(
        resourcePath("spritesheet-tiles-default.png"), {10 * 64 + 12, 5 * 64 + 12, 40, 40});

    LoadMap(engine, resourcePath("world.map"), spawnerSprite, {40, 40});

    // Load sprites
    std::string characterSheet = resourcePath("spritesheet-characters-default.png");
    ECSEngine::SpriteID idleSprite = sp.RegisterSprite(characterSheet, {128, 768, 128, 128});
    ECSEngine::SpriteID walk1Sprite = sp.RegisterSprite(characterSheet, {128, 128, 128, 128});
    ECSEngine::SpriteID walk2Sprite = sp.RegisterSprite(characterSheet, {128, 256, 128, 128});
    ECSEngine::SpriteID jumpSprite = sp.RegisterSprite(characterSheet, {128, 384, 128, 128});
    ECSEngine::SpriteID fallSprite = sp.RegisterSprite(characterSheet, {128, 640, 128, 128});
    ECSEngine::SpriteID dashSprite = sp.RegisterSprite(characterSheet, {128, 896, 128, 128});

    // Place player
    ECSEngine::EntityID player = em.CreateEntity();

    ECSEngine::Point2D playerStartPos = ECSEngine::Point2D(768, 512);
    em.AddComponent(player, ECSEngine::LocationComponent{.loc = playerStartPos});
    em.AddComponent(player, ECSEngine::MovementComponent{.velocity = ECSEngine::Point2D(0, 0)});
    em.AddComponent(player,
                    ECSEngine::GravityComponent{.acceleration = ECSEngine::Point2D(0, 700)});
    em.AddComponent(player, ECSEngine::RespawnComponent{.loc = playerStartPos});

    em.AddComponent(player,
                    ECSEngine::InputComponent(idleSprite, walk1Sprite, walk2Sprite, jumpSprite,
                                              fallSprite, dashSprite, footstepSound, landingSound,
                                              jumpSound, jumpHighSound, dashSound, 1));

    em.AddComponent(
        player, ECSEngine::CollisionComponent{.localBounds = ECSEngine::Rect(-22, -70, 44, 70)});

    em.AddComponent(player, ECSEngine::SpriteComponent{
                                .spriteID = idleSprite,
                                .transform = ECSEngine::Transform2D::Translation({-64, -128}),
                                .depth = 100,
                                .worldSpace = true});

    // Setup score component
    ECSEngine::ScoreComponent scoreComp = {};
    for (int i = 0; i < 10; i++) {
        scoreComp.digitSpriteID[i] = sp.RegisterSprite(
            resourcePath("spritesheet-tiles-default.png"), {832, float(13 - i) * 64, 64, 64});
    }

    ECSEngine::EntityID score = em.CreateEntity();
    em.AddComponent(score, scoreComp);

    // Add pause instruction
    std::string titleSheet = resourcePath("titlePage.png");
    ECSEngine::SpriteID inGameInstructionSprite = sp.RegisterSprite(titleSheet, {918, 768, 240, 30});

    ECSEngine::EntityID inGameInstruction = em.CreateEntity();
    em.AddComponent(
        inGameInstruction,
        ECSEngine::SpriteComponent{.spriteID = inGameInstructionSprite,
                                   .transform = ECSEngine::Transform2D::Translation({780, 10}),
                                   .worldSpace = false});


    // Setup Camera
    ECSEngine::EntityID camera = em.CreateEntity();
    em.AddComponent(camera, ECSEngine::CameraComponent{.position = playerStartPos,
                                                       .paralaxScenes = {backgroundScene1, backgroundScene2}});
    em.AddComponent(camera, ECSEngine::CameraFollower{.targetID = player,
                                                      .hardExclusion = {256, 256, 512, 512},
                                                      .softExclusion = {448, 352, 128, 416},
                                                      .speed = 128});
    em.AddComponent(camera, ECSEngine::CameraShake{});

    // Add all systems
    auto& sm = engine.GetCurrentSystemManager();
    sm.AddSystem(std::make_unique<ECSEngine::InputSystem<COMPONENTS>>());
    sm.AddSystem(std::make_unique<ECSEngine::GravitySystem<COMPONENTS>>());
    sm.AddSystem(std::make_unique<ECSEngine::MovementSystem<COMPONENTS>>());
    sm.AddSystem(std::make_unique<ECSEngine::CollisionLateSystem<COMPONENTS>>());
    sm.AddSystem(std::make_unique<ECSEngine::CollisionSystem<COMPONENTS>>());
    sm.AddSystem(std::make_unique<ECSEngine::ScoreSystem<COMPONENTS>>());
    sm.AddSystem(std::make_unique<ECSEngine::CameraSystem<COMPONENTS>>());
    sm.AddSystem(std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());
    sm.AddSystem(std::make_unique<ECSEngine::SpawnSystem<COMPONENTS>>());



    // Create the title scene ---------------------------------------------------------------------------------
    engine.AddScene(engine.MakeScene());

    // Managers
    auto& emTitle = engine.GetScene()->GetEntityManager();

    // Load sprites
    ECSEngine::SpriteID titleSprite = sp.RegisterSprite(titleSheet, {0, 0, 1024, 768});
    ECSEngine::SpriteID instructionSprite = sp.RegisterSprite(titleSheet, {0, 768, 918, 113});

    // Create entities
    ECSEngine::EntityID titleBG = emTitle.CreateEntity();
    emTitle.AddComponent(titleBG,
                         ECSEngine::SpriteComponent{.spriteID = titleSprite, .worldSpace = false});
    emTitle.AddComponent(
        titleBG, ECSEngine::InputComponent(idleSprite, walk1Sprite, walk2Sprite, jumpSprite,
                                           fallSprite, dashSprite, footstepSound, landingSound,
                                           jumpSound, jumpHighSound, dashSound, 1));

    ECSEngine::EntityID titleInstruction = emTitle.CreateEntity();
    emTitle.AddComponent(
        titleInstruction,
        ECSEngine::SpriteComponent{.spriteID = instructionSprite,
                                   .transform = ECSEngine::Transform2D::Translation({53, 576}),
                                   .worldSpace = false});

    // Add all systems
    auto& smTitle = engine.GetScene()->GetSystemManager();
    smTitle.AddSystem(std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());
    smTitle.AddSystem(std::make_unique<ECSEngine::InputSystemMenu<COMPONENTS>>());



    // Create the pause scene ---------------------------------------------------------------------------------
    engine.AddScene(engine.MakeScene());

    // Managers
    auto& emPause = engine.GetScene()->GetEntityManager();

    // Load sprites
    ECSEngine::SpriteID pauseSprite = sp.RegisterSprite(titleSheet, {1024, 0, 1024, 768});

    // Create entities
    ECSEngine::EntityID pauseBG = emPause.CreateEntity();
    emPause.AddComponent(pauseBG,
                         ECSEngine::SpriteComponent{.spriteID = pauseSprite, .worldSpace = false});
    emPause.AddComponent(
        pauseBG, ECSEngine::InputComponent(idleSprite, walk1Sprite, walk2Sprite, jumpSprite,
                                           fallSprite, dashSprite, footstepSound, landingSound,
                                           jumpSound, jumpHighSound, dashSound, 1));

    ECSEngine::EntityID pauseInstruction = emPause.CreateEntity();
    emPause.AddComponent(
        pauseInstruction,
        ECSEngine::SpriteComponent{.spriteID = instructionSprite,
                                   .transform = ECSEngine::Transform2D::Translation({53, 576}),
                                   .worldSpace = false});

    // Add all systems
    auto& smPause = engine.GetScene()->GetSystemManager();
    smPause.AddSystem(std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());
    smPause.AddSystem(std::make_unique<ECSEngine::InputSystemMenu<COMPONENTS>>());

    engine.SetPause(engine.GetScene());
    engine.PopPause();


    engine.Run();
    return 0;
}
