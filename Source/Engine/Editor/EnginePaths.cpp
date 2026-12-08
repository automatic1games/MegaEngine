#include "EnginePaths.h"
#include "Core/FileSystem.h"

namespace Mega::EngineContent {

	static std::filesystem::path g_RootDirectory;
	static std::filesystem::path g_ContentRoot;
	static std::filesystem::path g_ShadersRoot;

	void Init()
	{
		g_RootDirectory = Mega::FileSystem::GoUpDirectories(Mega::FileSystem::GetExecutableDir(), 3);
		g_ContentRoot = Mega::FileSystem::GoUpDirectories(Mega::FileSystem::GetExecutableDir(), 3) / "Resources" / "EngineContent";
		g_ShadersRoot = Mega::FileSystem::GoUpDirectories(Mega::FileSystem::GetExecutableDir(), 3) / "Shaders";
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