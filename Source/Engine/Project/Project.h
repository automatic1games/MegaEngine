#pragma once

#include "ProjectConfig.h"

namespace Mega {

	class MEGA_API Project : public RefCounted
	{
	public:
		static const std::filesystem::path& GetProjectDirectory();
		static std::filesystem::path GetContentDirectory();
		static std::filesystem::path GetContentFileSystemPath(const std::filesystem::path& path);

		inline static Ref<Project> GetActiveProject() { return s_ActiveProject; }
		inline const ProjectConfig& GetConfig() const { return m_ProjectConfig; }
		inline void SetConfig(const ProjectConfig& config) { m_ProjectConfig = config; }

		inline const std::filesystem::path& GetDirectory() const { return m_ProjectDirectory; }
		inline void SetDirectory(const std::filesystem::path& dir) { m_ProjectDirectory = dir; }

		static Ref<Project> New();
		static Ref<Project> Load(const std::filesystem::path& path);
		static bool SaveActiveProject(const std::filesystem::path& path);

	private:
		ProjectConfig m_ProjectConfig;
		std::filesystem::path m_ProjectDirectory;
		inline static Ref<Project> s_ActiveProject;
	};
}