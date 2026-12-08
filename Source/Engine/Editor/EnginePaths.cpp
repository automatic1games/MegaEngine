#include "EnginePaths.h"
#include "Core/FileSystem.h"

namespace Mega::EngineContent {

	static std::filesystem::path g_RootDirectory;
	static std::filesystem::path g_ContentRoot;
	static std::filesystem::path g_ShadersRoot;

	void Init()
	{
		std::filesystem::path root;

#ifdef MEGA_ENGINE_ROOT
	root = MEGA_ENGINE_ROOT;   // dev builds: engine knows where its sources live
#endif

		std::error_code ec;
		if (root.empty() || !std::filesystem::exists(root / "Shaders", ec))
			root = Mega::FileSystem::GoUpDirectories(Mega::FileSystem::GetExecutableDir(), 3); // shipped layout

		g_RootDirectory = root;
		g_ContentRoot = root / "Resources" / "EngineContent";
		g_ShadersRoot = root / "Shaders";
	}

	std::filesystem::path GetRoot(std::string_view relativePath)
	{
		return (g_RootDirectory / relativePath).lexically_normal();
	}

	std::filesystem::path Get(std::string_view relativePath)
	{
		return (g_ContentRoot / relativePath).lexically_normal();
	}

	std::filesystem::path Shaders(std::string_view relativePath)
	{
		return (g_ShadersRoot / relativePath).lexically_normal();
	}

	MEGA_API std::filesystem::path GetEngineRootPath()
	{
		return g_ContentRoot.lexically_normal();
	}

}