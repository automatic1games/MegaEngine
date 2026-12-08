#pragma once
#include "Core/Log.h"

#include <iostream>

#define ME_ASSERT(condition, message)\
	if(!(condition))\
	{\
		ME_CORE_ASSERT_LOG("ASSERTION: {0} | {1} | {2}:{3}", #condition, message, __FILE__, __LINE__);\
		ME_DEBUG_BREAK();\
	}

#define ME_ASSERT_EDITOR(condition, message)\
	if(!(condition))\
	{\
		ME_EDITOR_ASSERT_LOG("ASSERTION: {0} | {1} | {2}:{3}", #condition, message, __FILE__, __LINE__);\
		ME_DEBUG_BREAK();\
	}