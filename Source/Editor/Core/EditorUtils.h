#pragma once

#include "Core/CoreMinimal.h"
#include "Rendering/Materials/Texture.h"

#include <imgui.h>

#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#else
#include <array>
#include <cstdio>
#include <memory>
#endif

namespace MegaEditor {

	class EditorUtils
	{
	public:
		static void Init(ImGuiIO* io);
		static const uint GetMeshIcon();
		static ImFont* GetSelectedEntityNodeFont();
		static ImFont* GetTransformAxesFont();
		static ImFont* GetTransformValuesFont();
		static const uint GetDirectoryIcon();
		static const uint GetFileIcon();
		static const uint GetReturnIcon();
		static const uint GetEmptySceneThumbnail();
		static const uint GetBasicSceneThumbnail();
		static const ImVec2& GetScreenSize();
		static const uint GetCameraSettingsIcon();
		static const uint GetRenderingSettingsIcon();
		static const uint GetPointLightIcon();
		static const uint GetEditIcon();
		
		static String OpenFileDialog(const wchar_t* filterName, const wchar_t* filterPattern, const char* zenityPattern);

	private:
		static Ref<Mega::Texture> s_MeshIconTexture;
		static Ref<Mega::Texture> s_DirectoryIconTexture;
		static Ref<Mega::Texture> s_FileIconTexture;
		static Ref<Mega::Texture> s_ReturnIconTexture;
		static Ref<Mega::Texture> s_EmptySceneThumbnailTexture;
		static Ref<Mega::Texture> s_BasicSceneThumbnailTexture;
		static Ref<Mega::Texture> s_CameraSettingsIconTexture;
		static Ref<Mega::Texture> s_RenderingSettingsIconTexture;
		static Ref<Mega::Texture> s_PointLightIconTexture;
		static Ref<Mega::Texture> s_EditIconTexture;

		static ImGuiIO* s_ImGuiIO;
		static ImFont* s_SelectedEntityNodeFont;
		static ImFont* s_TransformAxesFont;
		static ImFont* s_TransformValuesFont;
	};
}