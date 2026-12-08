#pragma once

#include <unordered_map>

#include "MathUtil.h"
#include "Storage.h"
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

namespace ECSEngine {

using SpriteID = size_t;

class SpriteManager {
public:
    SpriteManager();
    ~SpriteManager() = default;
    [[nodiscard]] SpriteID RegisterSprite(const std::string& texturePath, const Rect& sourceRect);
    Rect& GetSprite(SpriteID id);
    sf::Texture& GetTexture() { return mAtlas; }

private:
    uint mRowMinY = 0, mRowMaxY = 0, mColMinX = 0;
    sf::Texture mAtlas = {};
    Storage<Rect> mSprites = {};
};

}  // namespace ECSEngine
