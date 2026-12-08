#include "GamePaths.h"
#include "FileSystem.h"

namespace Mega::GameContent {

	static std::filesystem::path g_AssetsRoot;

	void Init(const std::filesystem::path& assetsRoot)
	{
		g_AssetsRoot = FileSystem::RequireDirectory(assetsRoot);
	}

	std::filesystem::path Get(std::string_view relativePath)
	{
		return FileSystem::Resolve(g_AssetsRoot, relativePath);
	}

	std::filesystem::path GetRootPath() { return Get(); }
}
