#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

#include <filesystem>
#include <string_view>

namespace MegaEditor::EditorContent {

	MEGA_API void Init();
	MEGA_API void Init(const std::filesystem::path& editorContentRoot);

	MEGA_API std::filesystem::path Get(std::string_view relativePath = {});
	MEGA_API std::filesystem::path GetRootPath();
}
