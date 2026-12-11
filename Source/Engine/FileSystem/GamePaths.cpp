#include "GamePaths.h"
#include "FileSystem.h"

namespace Mega::Assets {

	static std::filesystem::path g_AssetsRoot;

	void Init()
	{
		g_AssetsRoot = Mega::FileSystem::GoUpDirectories(Mega::FileSystem::GetExecutableDir(), 4) / "Projects" / "SampleGame" / "Assets";
	}

	std::filesystem::path Get(std::string_view relativePath)
	{
		return (g_AssetsRoot / relativePath).lexically_normal();
	}

	std::filesystem::path GetRootPath()
	{
		return g_AssetsRoot.lexically_normal();
	}

}