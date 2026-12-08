#pragma once

#include <filesystem>
#include <string_view>

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

namespace MegaEditor::EditorContent {

	MEGA_API void Init();

	MEGA_API std::filesystem::path Get(std::string_view relativePath);
	MEGA_API std::filesystem::path GetRootPath();
}