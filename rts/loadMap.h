#pragma once

#include "ShaderManager.h"
#include "main.h"

void LoadMap(Engine& engine, const std::string& path,
             ECSEngine::SpriteID spawnSprite1= ECSEngine::NullTicket, ECSEngine::SpriteID spawnSprite2= ECSEngine::NullTicket,
             ECSEngine::ShaderID spawnShader = ECSEngine::NullShader,
             ECSEngine::Point2D spawnSize = {});
