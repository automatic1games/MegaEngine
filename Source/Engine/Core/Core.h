#pragma once
 
#ifdef _MSC_VER
	#pragma warning(disable: 4251)
#endif
 
#ifdef MEGA_PLATFORM_WIN64
	#ifdef MEGA_BUILD_DLL
		#define MEGA_API __declspec(dllexport)
	#elif defined(MEGA_STATIC)
		#define MEGA_API
	#else
		#define MEGA_API __declspec(dllimport)
	#endif
#elif defined(MEGA_PLATFORM_LINUX)
	#ifdef MEGA_BUILD_DLL
		#define MEGA_API __attribute__((visibility("default")))
	#elif defined(MEGA_STATIC)
		#define MEGA_API
	#else
		#define MEGA_API
	#endif
#else
	#error Mega Engine only supports Windows and Linux
#endif


#if defined(_MSC_VER)
	#define ME_DEBUG_BREAK() __debugbreak()
#elif defined(__clang__)
	#define ME_DEBUG_BREAK() __builtin_debugtrap()
#else
	#include <signal>
	#define ME_DEBUG_BREAK() raise(SIGTRAP)
#endif