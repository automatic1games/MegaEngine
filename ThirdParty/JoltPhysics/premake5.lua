project "JoltPhysics"
    kind "StaticLib"
    language "C++"
    cppdialect "C++20"
    staticruntime "Off"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files {
        "Jolt/**.h",
        "Jolt/**.inl",
        "Jolt/**.cpp"
    }

    removefiles {
        "Jolt/Compute/CPU/**.cpp",
        "Jolt/Compute/DX12/**.cpp",
        "Jolt/Compute/VK/**.cpp",
        "Jolt/Shaders/**.cpp"
    }

    includedirs {
        "."
    }

    defines { "JPH_OBJECT_STREAM" }

    filter "action:vs2022"
        toolset "msc"

    filter "action:gmake"
        toolset "clang"
        buildoptions { "-Wall", "-Wextra", "-ffp-contract=off" }

    filter "action:gmake2"
        toolset "clang"
        buildoptions { "-Wall", "-Wextra", "-ffp-contract=off" }

    filter "system:windows"
        systemversion "latest"
        buildoptions { "/utf-8", "/fp:precise" }

    filter "system:linux"
        pic "On"

    filter "configurations:Debug"
        defines { "JPH_DEBUG", "JPH_DEBUG_RENDERER" }
        symbols "On"
        staticruntime "Off"

    filter "configurations:Release"
        defines { "JPH_DEBUG_RENDERER", "NDEBUG" }
        optimize "On"
        staticruntime "Off"

    filter "configurations:Shipping"
        defines { "NDEBUG" }
        optimize "On"
        staticruntime "On"

    filter {}