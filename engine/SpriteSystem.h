#pragma once

#include <iostream>
#include <unordered_map>

#include "Entity.h"
#include "EntityManager.h"
#include "InputComponent.h"
#include "LocationComponent.h"
#include "MathUtil.h"
#include "SFML/Graphics/Shader.hpp"
#include "SFML/System/Vector2.hpp"
#include "ShaderManager.h"
#include "SpriteComponent.h"
#include "SpriteManager.h"
#include "System.h"
#include "WindowManager.h"
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

namespace ECSEngine {

template <typename... Components>
class SpriteSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("SpriteSystem");
        return name;
    }

    sf::Vector2f TransformVertex(WindowManager& wm, SpriteComponent& spriteComp,
                                 Transform2D transform, Point2D objectPoint) {
        Point2D worldSpace = transform * objectPoint;

        Point2D windowSpace;
        if (spriteComp.worldSpace) {
            windowSpace = wm.WorldToWindow(worldSpace);
        } else {
            windowSpace = worldSpace;
        }

        return windowSpace.Round().AsSfmlVectorF();
    }

    static bool depthCompare(std::pair<EntityID, SpriteComponent>* a,
                             std::pair<EntityID, SpriteComponent>* b) {
        return a->second.depth < b->second.depth;
    }

    tSystemReturn Run(EngineView<Components...>* engine) override {
        WindowManager& wm = engine->GetCurrentWindowManager();
        SpriteManager& sm = engine->GetSpriteManager();
        EntityManager<Components...>& em = engine->GetCurrentEntityManager();
        auto& spriteStore = em.template GetComponentStorage<SpriteComponent>();

        std::vector<std::pair<EntityID, SpriteComponent>*> orderedSprites = {};
        for (std::pair<EntityID, SpriteComponent>& pair_ptr : spriteStore) {
            orderedSprites.push_back(&pair_ptr);
        }

        std::sort(orderedSprites.begin(), orderedSprites.end(), depthCompare);

        std::unordered_map<ShaderID, sf::VertexArray> shaderVerts = {};
        Point2D playerPosition = {};
        for (std::pair<EntityID, SpriteComponent>* pair : orderedSprites) {
            EntityID entityID = pair->first;
            SpriteComponent& spriteComp = pair->second;

            Rect bounds = sm.GetSprite(spriteComp.spriteID);
            ShaderID shaderId = spriteComp.shaderID;
            Transform2D transform = spriteComp.transform;

            // uncomment for evil
            // transform *= Transform2D::Rotation(0.03);

            if (em.template HasComponent<LocationComponent>(entityID)) {
                Point2D location = em.template GetComponent<LocationComponent>(entityID).loc;
                transform *= Transform2D::Translation(location);
            }

            if (em.template HasComponent<InputComponent>(entityID)) {
                playerPosition = TransformVertex(wm, spriteComp, transform, bounds.Size() / 2);
            }

            if (!shaderVerts.contains(shaderId)) {
                shaderVerts[shaderId] = sf::VertexArray{sf::PrimitiveType::Triangles};
            }

            Point2D center = TransformVertex(wm, spriteComp, transform, bounds.Size() * 0.5);
            if (center.DistanceSq({512, 384}) > 1024 * 1024) continue;

            sf::VertexArray& verts = shaderVerts[shaderId];
            size_t index = verts.getVertexCount();
            verts.resize(index + 6);

            verts[index + 0].position = TransformVertex(wm, spriteComp, transform, {0, 0});
            verts[index + 1].position = TransformVertex(wm, spriteComp, transform, bounds.Size());
            verts[index + 2].position =
                TransformVertex(wm, spriteComp, transform, {bounds.Width(), 0});
            verts[index + 3].position = TransformVertex(wm, spriteComp, transform, {0, 0});
            verts[index + 4].position =
                TransformVertex(wm, spriteComp, transform, {0, bounds.Height()});
            verts[index + 5].position = TransformVertex(wm, spriteComp, transform, bounds.Size());

            verts[index + 0].texCoords = bounds.topLeft.AsSfmlVectorF();
            verts[index + 1].texCoords = bounds.bottomRight.AsSfmlVectorF();
            verts[index + 2].texCoords = {bounds.bottomRight.x, bounds.topLeft.y};
            verts[index + 3].texCoords = bounds.topLeft.AsSfmlVectorF();
            verts[index + 4].texCoords = {bounds.topLeft.x, bounds.bottomRight.y};
            verts[index + 5].texCoords = bounds.bottomRight.AsSfmlVectorF();
        }

        ShaderManager& shm = engine->GetShaderManager();
        std::shared_ptr<sf::RenderWindow> window = wm.GetWindow();

        sf::RenderStates states;
        states.texture = &sm.GetTexture();

        for (auto& pair : shaderVerts) {
            if (pair.first != NullShader) {
                sf::Shader* shader = shm.GetShader(pair.first).get();
                shader->setUniform("time", wm.runtime);
                states.shader = shader;
            } else {
                states.shader = NULL;
            }

            window->draw(pair.second, states);
        }

        return kContinue;
    }
};

}  // namespace ECSEngine
