#pragma once

#include "JsonAlias.h"
#include "Project/Project.h"

namespace nlohmann {

	template<>
	struct adl_serializer<ProjectConfig>
	{
		static void to_json(JSON& j, const ProjectConfig& config) 
		{
			j = JSON{
				{ "Version", config.Version },
				{ "Project Name", config.Name },
				{ "Editor Start Scene", config.EditorStartScene },
				{ "Game Start Scene", config.GameStartScene },
				{ "Content Directory", config.ContentDirectory }
			};
		}

		static void from_json(const JSON& j, ProjectConfig& config)
		{
			j.at("Version").get_to(config.Version);
			j.at("Project Name").get_to(config.Name);
			j.at("Editor Start Scene").get_to(config.EditorStartScene);
			j.at("Game Start Scene").get_to(config.GameStartScene);
			j.at("Content Directory").get_to(config.ContentDirectory);
		}
	};

	template<>
	struct adl_serializer<Ref<Mega::Project>>
	{
		static void to_json(JSON& j, const Ref<Mega::Project>& project)
		{
			if (!project) { j = nullptr; return; }
			j = JSON{
				{ "Project Directory", project->GetProjectDirectory() },
				{ "Project Config", project->GetConfig() }
			};
		}

		static void from_json(const JSON& j, Ref<Mega::Project>& project)
		{
			if (j.is_null()) { project = nullptr; return; }

			if (!project)
				project = CreateRef<Mega::Project>();

			project->SetDirectory(j.at("Project Directory").get<std::filesystem::path>());
			project->SetConfig(j.at("Project Config").get<ProjectConfig>());
		}
	};

}