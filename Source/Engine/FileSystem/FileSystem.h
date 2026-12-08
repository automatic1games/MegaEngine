#pragma once

#include "Core/Log.h"

#include <filesystem>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#if defined(_WIN32)
	#ifndef NOMINMAX
		#define NOMINMAX
	#endif
	#include <Windows.h>
#elif defined(__APPLE__)
	#include <mach-o/dyld.h>
	#include <climits>
#elif defined(__linux__)
	#include <unistd.h>
	#include <climits>
#endif

namespace Mega::FileSystem {

	inline std::filesystem::path GoUpDirectories(std::filesystem::path path, std::uint32_t count)
	{
		for (std::uint32_t i = 0; i < count; i++)
			path = path.parent_path();

		return path;
	}

	inline std::filesystem::path GetExecutableDir()
	{
#if defined(_WIN32)
		std::vector<wchar_t> buffer(256);
		for (;;)
		{
			const DWORD length = GetModuleFileNameW(nullptr, buffer.data(),
				static_cast<DWORD>(buffer.size()));
			if (length == 0)
				return {};
			if (length < buffer.size())
				return std::filesystem::path(buffer.data(), buffer.data() + length).parent_path();
			if (buffer.size() >= 32768)
				return {};
			buffer.resize(buffer.size() * 2);
		}

#elif defined(__APPLE__)
		std::uint32_t size = 0;
		char probe = '\0';
		if (_NSGetExecutablePath(&probe, &size) == 0 || size == 0)
			return {};
		std::vector<char> buffer(size);
		if (_NSGetExecutablePath(buffer.data(), &size) != 0)
			return {};
		std::error_code ec;
		auto executable = std::filesystem::canonical(buffer.data(), ec);
		return ec ? std::filesystem::path{} : executable.parent_path();

#elif defined(__linux__)
		std::error_code ec;
		auto path = std::filesystem::canonical("/proc/self/exe", ec);
		if (ec)
			return {};
		return path.parent_path();

#else
#error "GetExecutableDir() not implemented for this platform"
#endif

	}
	inline std::filesystem::path FromUtf8(std::string_view value)
	{
		return std::filesystem::path(std::u8string(value.begin(), value.end()));
	}

	inline std::filesystem::path RequireDirectory(const std::filesystem::path& directory)
	{
		if (!directory.is_absolute())
			throw std::invalid_argument("Expected an absolute directory: " + directory.string());

		auto normalized = directory.lexically_normal();
		std::error_code ec;
		if (!std::filesystem::is_directory(normalized, ec))
			ME_CORE_ERROR("Missing or inaccessible directory: {}", normalized.string());

		return normalized;
	}

	inline std::filesystem::path Resolve(const std::filesystem::path& root, std::string_view relativePath = {})
	{
		if (root.empty())
			throw std::logic_error("Content root has not been initialized");

		if (relativePath.empty())
			return root;

		const auto relative = FromUtf8(relativePath);
		if (relative.has_root_path())
			throw std::invalid_argument("Expected a root-relative content path");

		const auto normalized = relative.lexically_normal();
		if (!normalized.empty() && *normalized.begin() == "..")
			throw std::invalid_argument("Content path escapes its root");

		if (normalized.empty() || normalized == ".")
			return root;

		return (root / normalized).lexically_normal();
	}
}