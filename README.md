# Mega Engine

**Internal Engineering Repository**

Mega Engine is a proprietary C++20 3D game engine with a standalone editor, an entity-component architecture, a physically based deferred renderer, and a graphics API abstraction layer.

## Development environment

| | Windows | Linux |
|---|---|---|
| Target platform | Windows x64 | Linux |
| Compiler | C++20 / MSVC (recommended) | C++20 / Clang |
| Development tools | Visual Studio 2022 / 2026 | GDB |

### Windows

From the repository root, run:

```powershell
.\\Build\\Windows\\GenerateVisualStudioFiles.bat
```

Open the generated Visual Studio solution, build it, and launch `MegaEditor`.

### Linux

From the repository root, run:

```bash
cd Build/Linux
./SetupToolchain.sh --install-deps
./GenerateProjectFiles.sh
```

Build the generated project and launch `MegaEditor`.

## Repository layout

```text
MegaEngine/
├── Build/
│   ├── Linux/              # Linux toolchain and project generation
│   └── Windows/            # Visual Studio project generation
├── Source/
│   ├── Engine/             # Core engine systems
|   └── Editor/             # Standalone editor application
├── Shaders/                # Engine shaders
├── ThirdParty/             # Vendored third-party dependencies
├── Resources/              # Engine and editor assets
└── Projects/
    └── SampleGame/         # Sample game project
```

## Engine architecture

### Runtime

The runtime uses EnTT for entity and component storage, with UUID-based entity identity and scene-managed entity lifetimes. Scene serialization uses JSON and relative asset paths, with `SaveScene` and `LoadScene` providing persistence.

Core components:

- **Identity and transforms:** `IdComponent`, `TagComponent`, `TransformComponent`
- **Geometry and materials:** `MeshComponent`, `StaticMeshComponent`, `MaterialComponent`
- **Lighting and environment:** `DirectionalLightComponent`, `PointLightComponent`, `SpotLightComponent`, `SkyboxComponent`, `PostProcessComponent`
- **Animation:** `AnimatorComponent`

Additional runtime services include SDL-based event translation and input handling, a layer system, random number generation, and math utilities under the `Mathf` namespace. Windows builds include dedicated GPU selection hints for NVIDIA Optimus and AMD PowerXpress.

Scene persistence covers identity, transforms, lights, static meshes, materials, textures, and post-processing settings.

### Rendering

The renderer is organized around `RendererAPI`, with bitfield-based `APIEnum` flags and a deferred shading pipeline.

| Subsystem | Current implementation |
|---|---|
| Geometry pass | G-buffer containing position, normal, albedo and material properties |
| Shading | Cook–Torrance BRDF; metallic/roughness PBR workflow |
| Shadows | Cascaded shadow maps with Poisson-disc sampling |
| Ambient occlusion | SSAO |
| Anti-aliasing | FXAA |
| Environment | Dedicated skybox pass |
| Post-processing | Configurable pipeline and gamma correction |
| Diagnostics | Cascade, depth, albedo, metallic, roughness, normal and position visualization; editor grid |

Materials use a slot-based assignment model for static meshes, with albedo, normal, metallic, roughness and ambient occlusion inputs. Textureless color materials are supported. Material import is handled through Assimp.

### Physics

The physics subsystem integrates Jolt Physics and manages physics actors throughout their runtime lifetimes. The current implementation includes box colliders (`BoxCollider`, `BoxColliderComponent`), viewport collider visualization, raycasting, and physics materials with friction and restitution.

### Animation

**Development status: In progress.**

Skeletal animation supports Assimp-based bone hierarchy extraction, linear interpolation of position and scale, spherical interpolation of rotation, and GPU vertex skinning. Playback is driven by `AnimatorComponent` through `Scene::OnUpdate`.

### Editor

`MegaEditor` provides the engine's standalone authoring environment. Its interface is built with Dear ImGui and ImGuizmo.

The current workspace includes a scene hierarchy, component and material inspection, asset and directory browsing, transform gizmos, performance statistics (FPS and frame time), integrated logging with file output, and a basic material editor. Entities can be created and destroyed at runtime.

## Third-party integrations

| Area | Dependencies |
|---|---|
| Platform and input | SDL3 |
| Entity-component system | EnTT |
| Physics | Jolt Physics |
| Editor UI | Dear ImGui, ImGuizmo |
| Mathematics | GLM |
| Logging | spdlog |
| Asset import and image handling | Assimp, stb |
| Serialization | nlohmann/json, cereal |

## Engineering backlog

The following items represent planned development work, not currently available functionality. No delivery dates or implementation order are specified.

| Workstream | Pending implementation |
|---|---|
| Rendering | SSR; real-time global illumination using precomputed light field probes; TAA; image-based lighting; bloom and additional post-processing; point and spot light shadows; GPU instancing and batching; particle system |
| Graphics API | Complete Vulkan backend through the RHI, including `VulkanSwapchain`, command buffers and render passes |
| Physics | Sphere, capsule and convex colliders; rigid body component with mass, drag and constraints; static and dynamic physics actors; trigger volumes and collision callbacks; character controller |
| Runtime | UUID-based asset registry and asset handles; shader and asset hot reload; prefab system |
| Scripting | Lua scripting; visual scripting; native C++ scripting for performance-critical behaviors |
| Editor | Asset drag-and-drop from the content browser into the viewport; Play in Editor with pause and stop; editor preferences and project settings; undo/redo |
| Animation | Further development of the existing skeletal animation system |
