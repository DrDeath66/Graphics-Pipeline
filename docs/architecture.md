# Architecture

Rules for where code goes, so the tree grows deliberately instead of accreting.
Add a directory when it has a file — not in anticipation of one.

## Layout

| Path | Holds | Notes |
|---|---|---|
| `include/gfx/` | Public headers of the engine library | The only include root consumers use |
| `src/app/` | Executable entry point, argument handling, app lifetime | Links against `gfx` |
| `src/gfx/` | Renderer implementation: device, swapchain, pipeline, resources | Added with the first renderer target |
| `src/core/` | Logging, assertions, file IO, small utilities | Added with its first user |
| `docs/` | Architecture, ADRs, notes | This file lives here |
| `shaders/` | GLSL sources; compiled to SPIR-V at build time | Added with the first pipeline |
| `tests/` | Unit tests (mirror `src/`) and later golden-image tests | Added with the first test |
| `tools/` | Shader/asset build scripts | Added when a manual step appears twice |

Deliberately absent for now: `assets/`, `external/`, `src/platform/`. Each one
gets created together with the file that needs it.

## Dependency direction

```
app  ->  gfx  ->  core
```

- `core` depends on nothing in this repository and never includes `Vulkan`.
- `gfx` owns all Vulkan headers and handles; they do not leak into public
  headers where avoidable, and never into `app`.
- `app` orchestrates; it does not call Vulkan entry points directly.
- A dependency pointing backwards (e.g. `core` including `gfx`) is a design bug,
  not a build fix.

## Conventions

- One target per module; a new module gets a `CMakeLists.txt` section, not a new
  root-level file.
- Public symbols live in `namespace gfx`. Non-header-visible helpers go in an
  anonymous namespace in the `.cpp`.
- Every target links `gfx_options` so warning policy stays in one place.
- Shaders are compiled by the build, not by hand; a `.spv` file is never
  committed.
- Anything reaching the GPU is `VkHandle`-shaped RAII or explicitly destroyed in
  reverse creation order; no `new`.

## Deliberately undecided

Tracked as their own issues when they come up, not silently chosen here:
validation layers in dev builds, `volk` vs the plain loader, `shaderc` vs
`glslc`, memory allocator (VMA), and how assets are packaged.
