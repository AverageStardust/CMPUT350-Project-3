#include "ShaderManager.h"

namespace ECSEngine {

ShaderID ShaderManager::RegisterShader(const std::string &shaderPath) {
    std::shared_ptr<sf::Shader> newShader = std::make_shared<sf::Shader>();

    if (!newShader->loadFromFile(shaderPath, sf::Shader::Type::Fragment)) {
        throw std::runtime_error("Could not load shader");
    }

    return (ShaderID)managedShaders.Store(newShader);
}

std::shared_ptr<sf::Shader> ShaderManager::GetShader(ShaderID id) { return managedShaders.Get(id); }

}  // namespace ECSEngine
