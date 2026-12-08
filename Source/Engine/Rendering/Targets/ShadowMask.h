#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

namespace Mega {

	struct ShadowMaskInfo
	{
		uint Width;
		uint Height;
		uint ShadowMaskTexture;
		uint ShadowMaskFBO;
	};

	class MEGA_API ShadowMask : public RefCounted
	{
	public:
		virtual ~ShadowMask() = default;

		virtual void BindShadowMask() = 0;
		virtual void BindShadowMaskTexture() = 0;
		virtual void UnbindShadowMask() = 0;
		virtual void ResizeShadowMask(uint width, uint height) = 0;
		virtual void ClearShadowMask() = 0;

		static Ref<ShadowMask> Create();
	};
}
