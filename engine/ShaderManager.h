#pragma once

#include <unordered_map>

#include "MathUtil.h"
#include "Storage.h"
#include <SFML/Graphics/Shader.hpp>

namespace ECSEngine {

using ShaderID = size_t;
static constexpr ShaderID NullShader = NullTicket;

class ShaderManager {
public:
	ShaderManager() = default;
	~ShaderManager() = default;
	[[nodiscard]] ShaderID RegisterShader(const std::string& vertPath, const std::string& fragPath);
	std::shared_ptr<sf::Shader> GetShader(ShaderID id);

    Storage<std::shared_ptr<sf::Shader>> managedShaders;

private:
};

}  // namespace ECSEngine
