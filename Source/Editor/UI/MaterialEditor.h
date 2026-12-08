#pragma once

#include "Components/Components.h"

namespace MegaEditor {

	class MaterialEditor
	{
	public:
		static void DrawMaterialEditor(bool& open, const Ref<Mega::Material>& mat);
	};
}