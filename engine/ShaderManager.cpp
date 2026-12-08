#include "ShaderManager.h"

namespace ECSEngine {

ShaderID ShaderManager::RegisterShader(const std::string& vertPath, const std::string& fragPath) {
    std::shared_ptr<sf::Shader> newShader = std::make_shared<sf::Shader>();

    if (vertPath != "") {
        if (!newShader->loadFromFile(vertPath, sf::Shader::Type::Vertex)) {
            throw std::runtime_error("Could not load shader");
        }
    }

    if (fragPath != "") {
        if (!newShader->loadFromFile(fragPath, sf::Shader::Type::Fragment)) {
            throw std::runtime_error("Could not load shader");
        }
    }

    return (ShaderID)managedShaders.Store(newShader);
}

std::shared_ptr<sf::Shader> ShaderManager::GetShader(ShaderID id) { return managedShaders.Get(id); }

}  // namespace ECSEngine
