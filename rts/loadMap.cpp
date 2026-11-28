#include "loadMap.h"

#include <cstdio>
#include <fstream>
#include <string>
#include <unordered_map>

#include "CollisionComponent.h"
#include "EntityManager.h"
#include "LocationComponent.h"
#include "MathUtil.h"
#include "SpawnComponent.h"
#include "SpriteComponent.h"
#include "SpriteManager.h"
#include "Storage.h"
#include "WindowManager.h"
#include "main.h"
#include "resource.h"

struct TileType {
    char symbol;
    ECSEngine::SpriteID spriteID;
    ECSEngine::Rect collisionBounds;
};

std::ifstream& expectStr(std::ifstream& os, const std::string expected) {
    std::string found;
    os >> found;

    if (found != expected) {
        throw std::runtime_error("Expected \"" + expected + "\" but found \"" + found + "\"");
    }

    return os;
}

std::ifstream& ReadPoint(std::ifstream& os, ECSEngine::Point2D& point) {
    float x, y;
    os >> x >> std::ws >> y;

    if (os.fail()) {
        throw std::runtime_error("Invalid rect");
    } else {
        point = ECSEngine::Point2D(x, y);
    }

    return os;
}

std::ifstream& ReadRect(std::ifstream& os, ECSEngine::Rect& rect) {
    float x, y, width, height;
    os >> x >> std::ws >> y >> std::ws >> width >> std::ws >> height >> std::ws;

    if (os.fail()) {
        throw std::runtime_error("Invalid rect");
    } else {
        rect = ECSEngine::Rect(x, y, width, height);
    }

    return os;
}

template <typename... Components>
bool ReadDictionaryLine(std::shared_ptr<SceneView<Components...>> scene, std::ifstream& file, int dictionaryType,
                        std::unordered_map<char, TileType>& dictionary) {
    std::string symbolStr;
    file >> symbolStr;

    if (symbolStr.length() != 1) {
        file.seekg(-symbolStr.length(), std::fstream::cur);
        return false;
    }
    char symbol = symbolStr[0];

    std::string sheetPath;
    file >> std::ws >> sheetPath >> std::ws;
    if (file.eof()) {
        throw std::runtime_error("Unexpected end of line");
    }

    ECSEngine::Rect sheetBounds;
    ReadRect(file, sheetBounds);
    file >> std::ws;

    ECSEngine::Ticket spriteId =
        scene->GetSpriteManager().RegisterSprite(resourcePath(sheetPath), sheetBounds);

    if (dictionaryType == 2) {
        ECSEngine::Rect collisionBounds;
        ReadRect(file, collisionBounds);
        file >> std::ws;
        dictionary[symbol] = TileType{symbol, spriteId, collisionBounds};
    } else {
        dictionary[symbol] = TileType{symbol, spriteId, {}};
    }

    return true;
}

template <typename... Components>
std::unordered_map<char, TileType> ReadDictionary(std::shared_ptr<SceneView<Components...>> scene, std::ifstream& file) {
    int dictionaryType;

    expectStr(file, "dictionary");
    file >> std::ws >> dictionaryType >> std::ws;

    bool validType = dictionaryType == 1 || dictionaryType == 2;
    if (file.fail() || !validType) {
        throw std::runtime_error("Invalid dictionary type");
    }

    std::unordered_map<char, TileType> dictionary;
    while (ReadDictionaryLine(scene, file, dictionaryType, dictionary));

    return dictionary;
}

template <typename... Components>
void AddTile(std::shared_ptr<SceneView<Components...>> scene, TileType& type, ECSEngine::Point2D position,
             ECSEngine::SpriteID spawnSprite, ECSEngine::Point2D spawnSize) {
    ECSEngine::EntityManager<COMPONENTS>& entityManager = scene->GetEntityManager();
    ECSEngine::EntityID entity = entityManager.CreateEntity();

    entityManager.AddComponent(entity, ECSEngine::LocationComponent{position});

    entityManager.AddComponent(entity, ECSEngine::SpriteComponent{
                                           .spriteID = type.spriteID,
                                           .worldSpace = true,
                                       });

    if (type.collisionBounds.Exists()) {
        entityManager.AddComponent(
            entity, ECSEngine::CollisionComponent{.isStatic = true,
                                                  .doesDamage = type.symbol == 'x',
                                                  .localBounds = type.collisionBounds});
    }

    if (type.symbol == 'S') {
        entityManager.AddComponent(
            entity, ECSEngine::SpawnComponent{.spawnSpriteID = spawnSprite,
                                              .spawnSize = spawnSize,
                                              .timeToNextSpawn = ECSEngine::FRAMES_PER_SECOND * 3,
                                              .timeBetweenSpawns = int(ECSEngine::FRAMES_PER_SECOND * 1.5),
                                              .totalSpawns = 25});
    }
}

template <typename... Components>
void ReadMap(std::shared_ptr<SceneView<Components...>> scene, std::ifstream& file, std::unordered_map<char, TileType>& dictonary,
             ECSEngine::SpriteID spawnSprite, ECSEngine::Point2D spawnSize) {
    expectStr(file, "map");
    file >> std::ws;

    expectStr(file, "origin");
    ECSEngine::Point2D origin;
    ReadPoint(file, origin);
    file >> std::ws;

    expectStr(file, "tile");
    ECSEngine::Point2D tileStride;
    ReadPoint(file, tileStride);
    file >> std::ws;

    expectStr(file, "size");
    ECSEngine::Point2D mapSize;
    ReadPoint(file, mapSize);
    file >> std::ws;

    for (int y = 0; y < mapSize.y; y++) {
        for (int x = 0; x < mapSize.x; x++) {
            ECSEngine::Point2D position =
                origin + tileStride.PairwiseMult(ECSEngine::Point2D(x, y));

            char symbol;
            file >> symbol;
            if (file.eof()) {
                throw std::runtime_error("Unexpected end of line");
            }

            if (symbol != '.') {
                if (dictonary.contains(symbol)) {
                    AddTile(scene, dictonary[symbol], position, spawnSprite, spawnSize);
                } else {
                    throw std::runtime_error("Undefined tile \"" + std::string{symbol} + "\"");
                }
            }
        }
        file >> std::ws;
    }
}

template <typename... Components>
void LoadMap(std::shared_ptr<SceneView<Components...>> scene, const std::string& path, ECSEngine::SpriteID spawnSprite,
             ECSEngine::Point2D spawnSize) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open map \"" + path + "\"");
    }

    std::unordered_map<char, TileType> dictonary = ReadDictionary(scene, file);
    ReadMap(scene, file, dictonary, spawnSprite, spawnSize);

    if (!file.eof()) {
        throw std::runtime_error("Expected end of file");
    }

    file.close();
}
