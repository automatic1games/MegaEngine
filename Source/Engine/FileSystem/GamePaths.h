#pragma once

#include <filesystem>
#include <string_view>

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

namespace Mega::GameContent {

	MEGA_API void Init(const std::filesystem::path& assetsRoot);
	MEGA_API std::filesystem::path Get(std::string_view relativePath = {});
	MEGA_API std::filesystem::path GetRootPath();
}
