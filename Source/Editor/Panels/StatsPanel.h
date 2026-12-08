#pragma once

#include "Core/CoreMinimal.h"

#include <imgui.h>

namespace MegaEditor {

	class StatsPanel
	{
	public:
		StatsPanel();
		StatsPanel(const char* name);
		~StatsPanel();

		void RenderPanel();

	private:
		String m_Name = "Stats";
	};
}