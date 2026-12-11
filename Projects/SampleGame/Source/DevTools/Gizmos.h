#pragma once

#include "Core/Core.h"
#include "GameContext.h"

#include <imgui.h>

namespace Dev {

	enum class GizmoTransformType : uint
	{
		Translate = 0,
		Rotate = 1,
		Scale = 2
	};

	enum class GizmoTransformSpace : uint
	{
		Local = 0,
		World = 1
	};

	class Gizmos
	{
	public:
		Gizmos(GameContext& context);
		~Gizmos();
		void Render(const Mat4x4& viewMatrix, const Mat4x4& projectionMatrix, const Vector2& windowSize);

	private:
		GameContext& m_Context;
		Mega::Entity m_SelectedEntity;
		float m_GridSize = 1.0f;
		bool m_Snap = false;

		GizmoTransformType m_GizmoTransformType = GizmoTransformType::Translate;
		GizmoTransformSpace m_GizmoTransformSpace = GizmoTransformSpace::World;
	};
}