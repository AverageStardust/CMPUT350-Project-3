#pragma once

#include "MathUtil.h"
#include "ShaderManager.h"
#include "SpriteManager.h"

namespace ECSEngine {

// The sprite rectangle is relative to the entity location in the world
// This is only defined if an entity also has a LocationComponent.
class SpawnComponent {
public:
    SpriteID spawnSpriteID1;
    SpriteID spawnSpriteID2;
    ShaderID spawnShaderID;
    Point2D spawnSize;
    int timeToNextSpawn;
    int timeBetweenSpawns;  // in frames
    int totalSpawns;
    float spawnRange;

private:
};

}  // namespace ECSEngine
