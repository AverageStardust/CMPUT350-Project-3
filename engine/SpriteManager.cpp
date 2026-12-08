#include "SpriteManager.h"

#include "SFML/Graphics/Image.hpp"
#include "SFML/Graphics/Texture.hpp"

namespace ECSEngine {

const int ATLAS_SIZE = 4096;

SpriteManager::SpriteManager() { mAtlas = sf::Texture({ATLAS_SIZE, ATLAS_SIZE}, false); }

SpriteID SpriteManager::RegisterSprite(const std::string& texturePath, const Rect& sourceRect) {
    sf::Texture spriteTexture;
    if (!spriteTexture.loadFromFile(texturePath, false, sourceRect.AsSfmlRectI())) {
        throw std::runtime_error("Could not load texture");
    }

    if (mColMinX + (uint)sourceRect.Width() > ATLAS_SIZE) {
        // move to next row
        mRowMinY = mRowMaxY;
        mColMinX = 0;
    }

    // update for when sprite is added to atlas
    mRowMaxY = std::max(mRowMaxY, mRowMinY + (uint)sourceRect.Height() + 1);
    uint oldColMinX = mColMinX;
    mColMinX += sourceRect.Width() + 1;

    // check we didn't overrun the atlas
    if (mColMinX > ATLAS_SIZE || mRowMaxY > ATLAS_SIZE) {
        sf::Image img = mAtlas.copyToImage();
        (void)img.saveToFile("atlas.png");
        throw std::runtime_error("Could not fit sprite in atlas");
    }

    // copy to atlas
    mAtlas.update(spriteTexture, {oldColMinX, mRowMinY});

    // register and return
    return mSprites.Store({(float)oldColMinX, (float)mRowMinY, sourceRect.Width(), sourceRect.Height()});
}

Rect& SpriteManager::GetSprite(SpriteID id) { return mSprites.Get(id); }

}  // namespace ECSEngine
