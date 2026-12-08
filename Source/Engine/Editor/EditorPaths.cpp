#include "EditorPaths.h"
#include "Core/FileSystem.h"

namespace MegaEditor::EditorContent {

	static std::filesystem::path g_ResourceRoot;

	void Init()
	{
		g_ResourceRoot = Mega::FileSystem::GoUpDirectories(Mega::FileSystem::GetExecutableDir(), 3) / "Resources" / "EditorContent";
	}

	std::filesystem::path Get(std::string_view relativePath)
	{
		return (g_ResourceRoot / relativePath).lexically_normal();
	}

	std::filesystem::path GetRootPath()
	{
		return g_ResourceRoot.lexically_normal();
	}

}