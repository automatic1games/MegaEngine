#pragma once

#include "Core/CoreMinimal.h"
#include "Rendering/Geometry/StaticMesh.h"
#include "Animation/Animator.h"

struct AnimatorComponent
{
	Ref<Mega::Animator> Animator;

	AnimatorComponent() = default;
	AnimatorComponent(const AnimatorComponent&) = default;
	AnimatorComponent(const Ref<Mega::Animator>& animator)
		: Animator(animator)
	{
	}
};