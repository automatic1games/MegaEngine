#include "EditorPaths.h"
#include "FileSystem.h"

namespace MegaEditor::EditorContent {

	static std::filesystem::path g_ResourceRoot;

	void Init(const std::filesystem::path& editorContentRoot)
	{
		g_ResourceRoot = Mega::FileSystem::RequireDirectory(editorContentRoot);
	}

	void Init()
	{
		if (!g_ResourceRoot.empty())
			return;

#ifdef MEGA_EDITOR_CONTENT_ROOT
		Init(Mega::FileSystem::FromUtf8(MEGA_EDITOR_CONTENT_ROOT));
#else
		throw std::logic_error("EditorContent::Init(editorContentRoot) must be called by the host");
#endif
	}

	std::filesystem::path Get(std::string_view relativePath)
	{
		return Mega::FileSystem::Resolve(g_ResourceRoot, relativePath);
	}

	std::filesystem::path GetRootPath() { return Get(); }
}
