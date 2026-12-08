#pragma once

#include <filesystem>
#include <string_view>

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

namespace Mega::EngineContent {

	MEGA_API void Init();
	MEGA_API void Init(const std::filesystem::path& engineRoot);

	MEGA_API std::filesystem::path GetRoot(std::string_view relativePath = {});
	MEGA_API std::filesystem::path Get(std::string_view relativePath = {});
	MEGA_API std::filesystem::path Shaders(std::string_view relativePath = {});
	MEGA_API std::filesystem::path GetEngineRootPath();
	MEGA_API std::filesystem::path GetContentRootPath();
	MEGA_API std::filesystem::path GetShadersRootPath();
}