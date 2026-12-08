#pragma once

#include <vector>

#include "ECSEngine.h"
#include "Entity.h"
#include "MathUtil.h"
#include "Scene.h"
#include "WindowManager.h"
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

namespace ECSEngine {

struct CameraComponent {
    Point2D position;  // [world coordinates] position in world coordinates
    std::vector<std::shared_ptr<GenericSceneView>> paralaxScenes = {};
    float worldUnitsPerPixel = 1;
    bool active = true;
};

struct CameraFollower {
    EntityID targetID;   // The entity that this camera follows
    Rect hardExclusion;  // [screen coordinates] Area where the camera is not allowed to go
                         // (negative of this rect)
    Rect softExclusion;  // [screen coordinates] Area where the camera is allowed to go (but will
                         // scroll out)
    float speed;
};

struct CameraShake {
    int frameTime = 0;
    Point2D direction = {};
};

}  // namespace ECSEngine
