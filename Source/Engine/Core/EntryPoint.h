#pragma once

#include "FileSystem/EnginePaths.h"
#include "FileSystem/EditorPaths.h"
#include "FileSystem/GamePaths.h"

#ifdef MEGA_PLATFORM_WIN64

#ifdef __cplusplus
extern "C" {
#endif
	__declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
#ifdef __cplusplus
}
#endif

#endif

#ifdef defined(_MSC_VER)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

extern Mega::Application* Mega::CreateApp();

int main(int argc, char** argv)
{
#ifdef defined(_MSC_VER)
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
	Mega::EngineContent::Init();
	MegaEditor::EditorContent::Init();
	Mega::Assets::Init();
	Mega::Log::Init();
	auto app = Mega::CreateApp();
	app->Run();
#ifdef defined(_MSC_VER)
	_CrtDumpMemoryLeaks();
#endif
	delete app;
}
