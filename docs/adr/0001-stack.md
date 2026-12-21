# ADR 0001 — Language, build system and graphics API

- **Status:** Accepted
- **Date:** 2026-12-21
- **Deciders:** project owner
- **Issue:** #1 (project scaffold)

## Context

The repository starts empty apart from a README. Before any directory structure
means anything, three choices have to be fixed, because they determine the
build, the toolchain on every developer machine, and the shape of every source
file that follows:

1. Implementation language and standard
2. Build system and dependency strategy
3. Graphics API and the windowing/input library around it

The project goal is a graphics pipeline built from first principles — explicit
resources, explicit synchronisation, shaders authored and compiled as part of
the build — rather than a scene assembled out of a framework.

## Decision

- **C++20**, no compiler extensions (`CMAKE_CXX_EXTENSIONS OFF`), exceptions
  available but not used for control flow in the render loop.
- **CMake ≥ 3.24** with `CMakePresets.json` (`dev`, `debug`, `ci`), Ninja as the
  generator. Dependencies come from `find_package` when the system provides
  them and `FetchContent` (pinned tag) otherwise — nothing vendored into the
  tree.
- **Vulkan**, targeting **1.3** where available and never below **1.1**
  (queried through `vkEnumerateInstanceVersion`; see `src/app/main.cpp`).
- **GLFW 3.4** for window creation, input and the platform surface
  (`GLFW_NO_API`, so Vulkan owns the graphics side), falling back to a pinned
  source build when no system package exists.
- Math library (glm), validation layers, and shader compilation tooling are
  deferred to their own ADRs rather than decided here.

## Alternatives considered

- **C++20 + OpenGL 4.6.** Lower friction to the first triangle, but hides the
  synchronisation and memory work that is the point of this project.
- **OpenGL first, Vulkan behind an abstraction later.** The abstraction would be
  rewritten as soon as the second backend needed barriers and descriptor sets;
  the cost of a dual path exceeds the cost of starting on Vulkan.
- **Direct3D 12.** Comparable explicitness but locks the project to Windows and
  loses Linux CI, which is what makes automated build verification cheap here.
- **A framework (bgfx, SDL_GPU, Dawn).** Would replace the pipeline authoring
  with framework configuration — the opposite of the goal.
- **Make/Meson/Bazel.** CMake is what both Windows and Linux CI hosts support
  out of the box, and presets keep configure flags out of documentation.

## Consequences

**Positive.** One toolchain path on Windows and Linux. The dependency story is
reproducible without committing third-party code. Explicitness from day one;
no later migration through an abstraction that was never load-bearing.

**Negative.** Higher per-feature cost: the first triangle needs an instance,
device, swapchain, render pass, pipeline and synchronisation before it appears.
Contributors need a Vulkan loader and (on Windows) the Vulkan SDK installed —
documented in the README rather than assumed.

**Neutral.** GLFW remains a swap-in-able detail; it touches windowing only, and
`gfx` never includes its headers.

## Open questions (own issues)

- Validation layers on by default in `dev`/`debug`, off in `ci`?
- `volk` for loader indirection, or link `Vulkan::Vulkan` directly until it hurts?
- `shaderc` at configure time vs invoking `glslc` from a build rule?
