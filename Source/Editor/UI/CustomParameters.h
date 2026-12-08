#pragma once

#include "Utils/Types.h"

#include <imgui.h>

namespace EditorUI {

	class CustomParameters
	{
	public:
		static void Checkbox(bool* otherBool, const char* label, bool enabled = true);
		static void Checkbox(bool* otherBool, const char* label, const bool* enabled)
		{
			Checkbox(otherBool, label, enabled != nullptr && *enabled);
		}

		static bool Int1(int* otherInt, const char* label, bool enabled = true);
		static bool Int1(int* otherInt, const char* label, const bool* enabled)
		{
			return Int1(otherInt, label, enabled != nullptr && *enabled);
		}

		static bool Float1(float* otherFloat, const char* label, bool enabled = true);
		static bool Float1(float* otherFloat, const char* label, const bool* enabled)
		{
			return Float1(otherFloat, label, enabled != nullptr && *enabled);
		}

		static bool Float2(Vector2* otherVector, const char* label, bool enabled = true);
		static bool Float2(Vector2* otherVector, const char* label, const bool* enabled)
		{
			return Float2(otherVector, label, enabled != nullptr && *enabled);
		}

		static bool Float3(Vector3* otherVector, const char* label, bool enabled = true);
		static bool Float3(Vector3* otherVector, const char* label, const bool* enabled)
		{
			return Float3(otherVector, label, enabled != nullptr && *enabled);
		}

		static bool Float4(Vector4* otherVector, const char* label, bool enabled = true);
		static bool Float4(Vector4* otherVector, const char* label, const bool* enabled)
		{
			return Float4(otherVector, label, enabled != nullptr && *enabled);
		}

		static bool DrawFloatParameter(const char* text, const char* groupLabel, Vector4 color, float* parameter, bool labelBox, bool enabled = true);
		static bool DrawFloatParameter(const char* text, const char* groupLabel, Vector4 color, float* parameter, bool labelBox, const bool* enabled)
		{
			return DrawFloatParameter(text, groupLabel, color, parameter, labelBox, enabled != nullptr && *enabled);
		}

		static bool DrawIntParameter(const char* text, const char* groupLabel, Vector4 color, int* parameter, bool labelBox, bool enabled = true);
		static bool DrawIntParameter(const char* text, const char* groupLabel, Vector4 color, int* parameter, bool labelBox, const bool* enabled)
		{
			return DrawIntParameter(text, groupLabel, color, parameter, labelBox, enabled != nullptr && *enabled);
		}

		static void DrawCheckbox(const char* text, const char* groupLabel, Vector4 color, bool* parameter, bool enabled = true);
		static void DrawCheckbox(const char* text, const char* groupLabel, Vector4 color, bool* parameter, const bool* enabled)
		{
			DrawCheckbox(text, groupLabel, color, parameter, enabled != nullptr && *enabled);
		}

	private:
		static bool DrawFloatComponents(float* components, int count, const char* const* labels, const char* groupLabel, bool enabled);
		
	private:
		// Color definitions for the parameter components (X, Y, Z, W) and their corresponding colors (Red, Green, Blue, Gray)
		static constexpr Vector4 s_ComponentColors[4] = {
			Vector4(0.611f, 0.0f, 0.0f, 1.0f), // Red - X/R
			Vector4(0.02f, 0.58f, 0.0f, 1.0f), // Green - Y/G
			Vector4(0.0f, 0.466f, 1.0f, 1.0f), // Blue - Z/B
			Vector4(0.4f, 0.4f, 0.4f, 1.0f)    // Gray - W/A
		};
	};
}