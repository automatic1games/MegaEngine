#include "Project.h"
#include "Serialization/ProjectSerializer.h"

const std::filesystem::path& Mega::Project::GetProjectDirectory()
{
	ME_ASSERT(s_ActiveProject, "Project is not valid!");
	return s_ActiveProject->m_ProjectDirectory;
}

std::filesystem::path Mega::Project::GetContentDirectory()
{
	ME_ASSERT(s_ActiveProject, "Project is not valid!");
	return GetProjectDirectory() / s_ActiveProject->m_ProjectConfig.ContentDirectory;
}

std::filesystem::path Mega::Project::GetContentFileSystemPath(const std::filesystem::path& path)
{
	ME_ASSERT(s_ActiveProject, "Project is not valid!");
	return GetContentDirectory() / path;
}

Ref<Mega::Project> Mega::Project::New()
{
	s_ActiveProject = CreateRef<Project>();
	return s_ActiveProject;
}

Ref<Mega::Project> Mega::Project::Load(const std::filesystem::path& path)
{
	return nullptr;
}

bool Mega::Project::SaveActiveProject(const std::filesystem::path& path)
{
	return false;
}
