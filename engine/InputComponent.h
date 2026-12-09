#pragma once

#include <limits.h>

#include <limits>

#include "SFML/Audio/Sound.hpp"
#include "ShaderManager.h"
#include "SoundManager.h"
#include "SpriteManager.h"
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Keyboard.hpp>

namespace ECSEngine {

struct InputComponent {
    InputComponent() {}
    InputComponent(SpriteID idleSprite, SpriteID walk1Sprite, SpriteID walk2Sprite,
                   SpriteID jumpSprite, SpriteID fallSprite, SpriteID dashSprite,
                   SoundID footstepSound, SoundID landingSound, SoundID jumpSound,
                   SoundID jumpHighSound, SoundID dashSound, SoundID starSound, ShaderID dashShader)
        : idleSprite(idleSprite),
          walk1Sprite(walk1Sprite),
          walk2Sprite(walk2Sprite),
          jumpSprite(jumpSprite),
          fallSprite(fallSprite),
          dashSprite(dashSprite),
          footstepSound(footstepSound),
          landingSound(landingSound),
          jumpSound(jumpSound),
          jumpHighSound(jumpHighSound),
          dashSound(dashSound),
          starSound(starSound),
          dashShader(dashShader) {}
    SpriteID idleSprite;
    SpriteID walk1Sprite;
    SpriteID walk2Sprite;
    SpriteID jumpSprite;
    SpriteID fallSprite;
    SpriteID dashSprite;
    SoundID footstepSound;
    SoundID landingSound;
    SoundID jumpSound;
    SoundID jumpHighSound;
    SoundID dashSound;
    SoundID starSound;
    ShaderID dashShader;

    float walkCycle = 0;

    bool allowJump = false;
    bool allowWallJump = false;
    uint maxDashes = 0;

    uint dashesLeft = 0;
    uint dashLockout = 0;
    uint jumpTime = 0;
    uint jumpBufferTime = 0;
    uint dashBufferTime = 0;
    uint timeSinceGround = std::numeric_limits<uint>::max() / 2;
    uint timeSinceLeftWall = std::numeric_limits<uint>::max() / 2;
    uint timeSinceRightWall = std::numeric_limits<uint>::max() / 2;
    uint slideSoundTimeout = 0;
};

}  // namespace ECSEngine
