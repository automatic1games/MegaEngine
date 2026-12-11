include "vendor/premake-plugins/export-compile-commands.lua"

newoption {
    trigger = "with-editor",
    description = "Include the editor project in the build"
}

workspace "MegaEngine"
    startproject "SampleGame"
    architecture "x64"
    configurations{
        "Debug",
        "Release",
        "Shipping"
    }
    
    defines { "JPH_OBJECT_STREAM" }

    filter "configurations:Debug"
        defines { "JPH_DEBUG", "JPH_DEBUG_RENDERER" }
        runtime "Debug"
        staticruntime "Off"

    filter "configurations:Release"
        defines { "JPH_DEBUG_RENDERER", "NDEBUG" }
        runtime "Release"
        staticruntime "Off"

    filter "configurations:Shipping"
        defines { "NDEBUG" }
        runtime "Release"
        staticruntime "On"

    filter {}

outputdir = "%{cfg.buildcfg}-x64"

IncludeDir = {}
IncludeDir["SDL"] = "ThirdParty/SDL/include"
IncludeDir["Glad"] = "ThirdParty/Glad/include"
IncludeDir["imgui"] = "ThirdParty/ImGui"
IncludeDir["glm"] = "ThirdParty/GLM"
IncludeDir["stb"] = "ThirdParty/stb"
IncludeDir["entt"] = "ThirdParty/entt/include"
IncludeDir["assimp"] = "ThirdParty/assimp/include"
IncludeDir["ImGuizmo"] = "ThirdParty/ImGuizmo/src"
IncludeDir["json"] = "ThirdParty/json/include"
IncludeDir["JoltPhysics"] = "ThirdParty/JoltPhysics"
IncludeDir["abseil"] = "ThirdParty/abseil-cpp"
IncludeDir["cereal"] = "ThirdParty/cereal/include"

include "ThirdParty/Glad"
include "ThirdParty/ImGui"
include "ThirdParty/ImGuizmo"
include "ThirdParty/assimp"
include "ThirdParty/JoltPhysics"

project "MegaEngine"
    location "Source/Engine"
    language "C++"

    targetdir ("Binaries/" .. outputdir .. "/%{prj.name}")
    objdir ("Intermediate/" .. outputdir .. "/%{prj.name}")
    
    files{
        "Source/Engine/**.h",
        "Source/Engine/**.cpp"
    }

    includedirs{
        "ThirdParty/spdlog/include",
        "%{IncludeDir.SDL}",
        "%{IncludeDir.Glad}",
        "%{IncludeDir.imgui}",
        "%{IncludeDir.glm}",
        "%{IncludeDir.entt}",
        "%{IncludeDir.stb}",
        "%{IncludeDir.assimp}",
        "%{IncludeDir.ImGuizmo}",
        "%{IncludeDir.json}",
        "%{IncludeDir.JoltPhysics}",
        "%{IncludeDir.abseil}",
        "%{IncludeDir.cereal}",
        "Source/Engine"
    }

    removefiles{
        "ThirdParty/GLM/glm/glm.cppm"
    }

    links{
        "SDL3",
        "Glad",
        "imgui",
        "ImGuizmo",
        "assimp",
        "JoltPhysics"
    }

    defines{
        "GLM_FORCE_DEPTH_ZERO_TO_ONE"
    }

    filter "action:vs2022"
        toolset "msc"

    filter "action:gmake"
        toolset "clang"
        buildoptions {
            "-Wall",
            "-Wextra"
        }

    filter "system:windows"
        cppdialect "C++20"
        systemversion "latest"
        defines{ "MEGA_PLATFORM_WIN64", "MEGA_BUILD_DLL" }
        links { "opengl32.lib", "imm32" }
        libdirs{ "ThirdParty/SDL/lib/x64" }
        buildoptions "/utf-8"

    filter "system:linux"
        cppdialect "C++20"
        defines{ "MEGA_PLATFORM_LINUX", "MEGA_BUILD_DLL" }
        links { "GL", "dl", "pthread", "X11" }
        libdirs{ "ThirdParty/SDL/lib/linux-x64" }
        pic "On"

    filter "configurations:Debug or Release"
    kind "SharedLib"
    defines "MEGA_BUILD_DLL"
    postbuildcommands{
        "{MKDIR} %{wks.location}/Binaries/" .. outputdir .. "/Projects/SampleGame",
        "{COPY} %{cfg.buildtarget.relpath} %{wks.location}/Binaries/" .. outputdir .. "/Projects/SampleGame"
    }
    if _OPTIONS["with-editor"] then
        postbuildcommands {
            "{MKDIR} %{wks.location}/Binaries/" .. outputdir .. "/MegaEditor",
            "{COPY} %{cfg.buildtarget.relpath} %{wks.location}/Binaries/" .. outputdir .. "/MegaEditor"
        }
    end

    filter "configurations:Shipping"
        kind "StaticLib"
        defines "MEGA_STATIC"
        postbuildcommands{
            "{MKDIR} %{wks.location}/Binaries/" .. outputdir .. "/Projects/SampleGame"
        }
        if _OPTIONS["with-editor"] then
            postbuildcommands {
                "{MKDIR} %{wks.location}/Binaries/" .. outputdir .. "/MegaEditor"
            }
        end

    filter { "configurations:Debug or Release or Shipping", "system:windows" }
        postbuildcommands{
            "{COPY} %{wks.location}/ThirdParty/SDL/lib/x64/SDL3.dll %{wks.location}/Binaries/" .. outputdir .. "/Projects/SampleGame"
        }
        if _OPTIONS["with-editor"] then
            postbuildcommands{
                "{COPY} %{wks.location}/ThirdParty/SDL/lib/x64/SDL3.dll %{wks.location}/Binaries/" .. outputdir .. "/MegaEditor"
            }
        end

    filter { "configurations:Debug or Release or Shipping", "system:linux" }
        postbuildcommands{
            "{COPY} %{wks.location}/ThirdParty/SDL/lib/linux-x64/libSDL3.so* %{wks.location}/Binaries/" .. outputdir .. "/Projects/SampleGame"
        }
        if _OPTIONS["with-editor"] then
            postbuildcommands{
                "{COPY} %{wks.location}/ThirdParty/SDL/lib/linux-x64/libSDL3.so* %{wks.location}/Binaries/" .. outputdir .. "/MegaEditor"
            }
        end

    filter "configurations:Debug"
        defines {
          "MEGA_DEBUG",
          "_DEBUG"  
        } 
        symbols "On"
        staticruntime "Off"

    filter "configurations:Release"
        defines {
            "MEGA_RELEASE",
            "NDEBUG"
        }
        optimize "On"
        staticruntime "Off"

    filter "configurations:Shipping"
        defines "MEGA_SHIPPING"
        optimize "On"
        staticruntime "On"
        
    filter {}

project "SampleGame"
    location "Projects/SampleGame"
    kind "ConsoleApp"
    language "C++"

    targetdir ("Binaries/" .. outputdir .. "/Projects/%{prj.name}")
    objdir ("Intermediate/" .. outputdir .. "/Projects/%{prj.name}")
    
    files{
        "Projects/%{prj.name}/Source/**.h",
        "Projects/%{prj.name}/Source/**.cpp",
    }

    links{
        "MegaEngine",
        "Glad",
        "imgui",
        "ImGuizmo",
        "JoltPhysics"
    }

    includedirs{
        "ThirdParty/spdlog/include",
        "ThirdParty/SDL/include",
        "ThirdParty/GLM",
        "ThirdParty/ImGui",
        "ThirdParty/stb",
        "ThirdParty/entt/include",
        "ThirdParty/ImGuizmo/src",
        "ThirdParty/assimp/include",
        "ThirdParty/json/include",
        "ThirdParty/JoltPhysics",
        "ThirdParty/abseil-cpp",
        "ThirdParty/cereal/include",
        "Source/Engine"
    }

    filter "action:vs2022"
        toolset "msc"

    filter "action:gmake"
        toolset "clang"
        buildoptions {
            "-Wall",
            "-Wextra"
        }


    filter "system:windows"
        cppdialect "C++20"
        systemversion "latest"

        defines{
            "MEGA_PLATFORM_WIN64"
        }

        links {
            "imm32"
        }

        filter "configurations:Debug"
            defines {
                "MEGA_DEBUG",
                " _DEBUG"  
            }
            symbols "On"
            staticruntime "Off"
            kind "ConsoleApp"

        filter "configurations:Release"
            defines {
                "MEGA_RELEASE",
                "NDEBUG"
            }
            optimize "On"
            staticruntime "Off"
            kind "ConsoleApp"

        filter "configurations:Shipping"
            defines "MEGA_SHIPPING"
            optimize "On"
            staticruntime "On"
            kind "ConsoleApp"

        filter {"system:windows"}  
            buildoptions "/utf-8"

        filter {}

    filter "system:linux"
        cppdialect "C++20"

        defines{
            "MEGA_PLATFORM_LINUX"
        }

        links {
            "SDL3",
            "dl",
            "pthread"
        }

        libdirs{
            "ThirdParty/SDL/lib/linux-x64"
        }

        filter { "system:linux", "configurations:Debug" }
            defines {
                "MEGA_DEBUG",
                "_DEBUG"
            }
            symbols "On"
            staticruntime "Off"
            kind "ConsoleApp"

        filter { "system:linux", "configurations:Release" }
            defines {
                "MEGA_RELEASE",
                "NDEBUG"
            }
            optimize "On"
            staticruntime "Off"
            kind "ConsoleApp"

        filter { "system:linux", "configurations:Shipping" }
            defines "MEGA_SHIPPING"
            optimize "On"
            staticruntime "On"
            kind "ConsoleApp"

        filter {}

if _OPTIONS["with-editor"] then
    
    project "MegaEditor"
    location "Source/Editor"
    kind "ConsoleApp"
    language "C++"

    targetdir ("Binaries/" .. outputdir .. "/%{prj.name}")
    objdir ("Intermediate/" .. outputdir .. "/%{prj.name}")
    
    files{
        "Source/Editor/**.h",
        "Source/Editor/**.cpp",
    }

    links{
        "MegaEngine",
        "Glad",
        "imgui",
        "ImGuizmo",
        "JoltPhysics"
    }

    dependson { "SampleGame" }

    includedirs{
        "ThirdParty/spdlog/include",
        "ThirdParty/SDL/include",
        "ThirdParty/GLM",
        "ThirdParty/ImGui",
        "ThirdParty/stb",
        "ThirdParty/entt/include",
        "ThirdParty/assimp/include",
        "ThirdParty/ImGuizmo/src",
        "ThirdParty/json/include",
        "ThirdParty/JoltPhysics",
        "ThirdParty/abseil-cpp",
        "ThirdParty/cereal/include",
        "Source/Engine",
        "%{IncludeDir.Glad}",
        "Source/Editor"
    }

    filter "action:vs2022"
        toolset "msc"

    filter "action:gmake"
        toolset "clang"
        buildoptions {
            "-Wall",
            "-Wextra"
        }


    filter "system:windows"
        cppdialect "C++20"
        systemversion "latest"

        defines{
            "MEGA_PLATFORM_WIN64"
        }

        links {
            "SDL3",
            "opengl32.lib",
            "imm32"
        }

        libdirs{
            "ThirdParty/SDL/lib/x64"
        }

        filter "configurations:Debug"
            defines {
                "MEGA_DEBUG",
                "_DEBUG"
            }
            symbols "On"
            staticruntime "Off"

        filter "configurations:Release"
            defines {
                "MEGA_RELEASE",
                "NDEBUG"
            }
            optimize "On"
            staticruntime "Off"

        filter "configurations:Shipping"
            defines "MEGA_SHIPPING"
            optimize "On"
            staticruntime "On"

        filter {"system:windows"}  
            buildoptions "/utf-8"
        
        filter {}

    filter "system:linux"
        cppdialect "C++20"

        defines{
            "MEGA_PLATFORM_LINUX"
        }

        links {
            "SDL3",
            "GL",
            "dl",
            "pthread",
            "X11"
        }

        libdirs{
            "ThirdParty/SDL/lib/linux-x64"
        }

        filter { "system:linux", "configurations:Debug" }
            defines {
                "MEGA_DEBUG",
                "_DEBUG"
            }
            symbols "On"
            staticruntime "Off"

        filter { "system:linux", "configurations:Release" }
            defines {
                "MEGA_RELEASE",
                "NDEBUG"
            }
            optimize "On"
            staticruntime "Off"

        filter { "system:linux", "configurations:Shipping" }
            defines "MEGA_SHIPPING"
            optimize "On"
            staticruntime "On"

        filter {}
end
