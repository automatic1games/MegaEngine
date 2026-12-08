#pragma once

#include <memory>
#include "Core.h"
#include "spdlog/spdlog.h"
#include <vector>
#include <numeric>

#define ME_CORE_TRACE(...) ::Mega::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define ME_CORE_INFO(...)  ::Mega::Log::GetCoreLogger()->info(__VA_ARGS__)
#define ME_CORE_WARN(...)  ::Mega::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define ME_CORE_ERROR(...) ::Mega::Log::GetCoreLogger()->error(__VA_ARGS__)
#define ME_CORE_CRITICAL(...) ::Mega::Log::GetCoreLogger()->critical(__VA_ARGS__)
#define ME_CORE_ASSERT_LOG(...) ::Mega::Log::GetCoreLogger()->debug(__VA_ARGS__)

#define ME_TRACE(...) ::Mega::Log::GetClientLogger()->trace(__VA_ARGS__)
#define ME_INFO(...)  ::Mega::Log::GetClientLogger()->info(__VA_ARGS__)
#define ME_WARN(...)  ::Mega::Log::GetClientLogger()->warn(__VA_ARGS__)
#define ME_ERROR(...) ::Mega::Log::GetClientLogger()->error(__VA_ARGS__)
#define ME_CRITICAL(...) ::Mega::Log::GetClientLogger()->critical(__VA_ARGS__)

#define ME_EDITOR_TRACE(...) ::Mega::Log::GetEditorLogger()->trace(__VA_ARGS__)
#define ME_EDITOR_INFO(...)  ::Mega::Log::GetEditorLogger()->info(__VA_ARGS__)
#define ME_EDITOR_WARN(...)  ::Mega::Log::GetEditorLogger()->warn(__VA_ARGS__)
#define ME_EDITOR_ERROR(...) ::Mega::Log::GetEditorLogger()->error(__VA_ARGS__)
#define ME_EDITOR_CRITICAL(...) ::Mega::Log::GetEditorLogger()->critical(__VA_ARGS__)
#define ME_EDITOR_ASSERT_LOG(...) ::Mega::Log::GetEditorLogger()->debug(__VA_ARGS__)

namespace Mega {

	class MEGA_API Log
	{
	public:
		static void Init();

		inline static std::shared_ptr<spdlog::logger>& GetCoreLogger()
		{
			return s_CoreLogger;
		}
		inline static std::shared_ptr<spdlog::logger>& GetClientLogger()
		{
			return s_ClientLogger;
		}
		inline static std::shared_ptr<spdlog::logger>& GetEditorLogger()
		{
			return s_EditorLogger;
		}

	private:
		static std::shared_ptr<spdlog::logger> s_CoreLogger;
		static std::shared_ptr<spdlog::logger> s_ClientLogger;
		static std::shared_ptr<spdlog::logger> s_EditorLogger;
	};
}
