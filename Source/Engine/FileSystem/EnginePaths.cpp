#include "EnginePaths.h"
#include "FileSystem.h"
#include <utility>

namespace Mega::EngineContent {

	struct Roots
	{
		std::filesystem::path Root;
		std::filesystem::path Content;
		std::filesystem::path Shaders;
	};

	static Roots g_Paths;

	void Init(const std::filesystem::path& engineRoot)
	{
		Roots paths;
		paths.Root = FileSystem::RequireDirectory(engineRoot);
		paths.Content = FileSystem::RequireDirectory(paths.Root / "Resources" / "EngineContent");
		paths.Shaders = FileSystem::RequireDirectory(paths.Root / "Shaders");
		g_Paths = std::move(paths);
	}

	void Init()
	{
		if (!g_Paths.Root.empty())
			return;

#ifdef MEGA_ENGINE_ROOT
		Init(FileSystem::FromUtf8(MEGA_ENGINE_ROOT));
#else
		throw std::logic_error("EngineContent::Init(engineRoot) must be called by the host");
#endif
	}

	std::filesystem::path GetRoot(std::string_view relativePath)
	{
		return FileSystem::Resolve(g_Paths.Root, relativePath);
	}

	std::filesystem::path Get(std::string_view relativePath)
	{
		return FileSystem::Resolve(g_Paths.Content, relativePath);
	}

	std::filesystem::path Shaders(std::string_view relativePath)
	{
		return FileSystem::Resolve(g_Paths.Shaders, relativePath);
	}

	std::filesystem::path GetEngineRootPath()	{ return GetRoot(); }
	std::filesystem::path GetContentRootPath()	{ return Get();		}
	std::filesystem::path GetShadersRootPath()	{ return Shaders(); }
}
