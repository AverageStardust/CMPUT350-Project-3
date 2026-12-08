#pragma once

#include "main.h"

void LoadMap(Engine& engine, const std::string& path,
             ECSEngine::SpriteID spawnSprite = ECSEngine::NullTicket,
             ECSEngine::Point2D spawnSize = {});
