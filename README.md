# Graphics Pipeline

A renderer built from first principles: C++20, CMake, Vulkan. No engine, no
framework — instance, device, swapchain, pipeline and synchronisation are all
explicit here.

**Status:** scaffold. The program creates a Vulkan instance, reports the loader
version and the visible physical devices, then opens an empty window. Nothing is
drawn yet.

## Requirements

| | Linux | Windows |
|---|---|---|
| Compiler | GCC 11+ / Clang 14+ | MSVC 2022 (19.3x) |
| Build | CMake ≥ 3.24, Ninja | CMake ≥ 3.24, Ninja |
| Vulkan | `libvulkan-dev` (loader + headers) | Vulkan SDK 1.3+ |
| GLFW | optional: `libglfw3-dev` 3.4 | not needed (fetched) |
| Display | X11 or Wayland for the window demo | desktop session for the window demo |

GLFW is used from the system when a 3.4 package is found and fetched from a
pinned source tag otherwise. On Linux the source build needs the X11 development
headers (`xorg-dev`) or the Wayland equivalents.

## Build

```bash
cmake --preset dev
cmake --build --preset dev
./build/dev/bin/gfx_pipeline      # build\dev\bin\gfx_pipeline.exe on Windows
```

`debug` and `ci` presets exist alongside `dev`; all three write into
`build/<preset>/`. Expect a non-zero exit on a headless machine — the Vulkan
probe runs, then window creation legitimately fails.

## Layout

```
CMakeLists.txt      one top-level build; targets added as modules appear
CMakePresets.json   dev / debug / ci
include/gfx/        public headers of the engine library
src/app/            executable entry point
docs/               architecture rules and ADRs
```

Directories for the renderer (`src/gfx/`), shaders, tests and tools are created
by the changes that need them, not in advance. `docs/architecture.md` states the
rules, `docs/adr/0001-stack.md` records why the stack is what it is.

## Continuous integration

`.github/workflows/build.yml` runs on every push and pull request. A Linux job
(GCC, Ninja) builds the `ci` preset and smoke-runs the binary against the
lavapipe software driver on a virtual display; a Windows job (MSVC) builds the
same preset and smoke-runs it under lavapipe on the runner's desktop. Both
assert that an instance was created, that at least one physical device is
visible and that the window opened, require the process to still be in its event
loop at a timeout, and upload the run log as an artifact. Warnings are errors in
CI only, where the compiler is pinned.

The Linux job also enforces `.clang-format`: `clang-format --dry-run --Werror`
over every tracked source and header under `src/` and `include/`, enumerated
from the checkout rather than a hand-written list. The check is advisory — it is
not one of the status checks required on `main`.

A third job republishes each build job's verdict as a commit status, so a run
can be read by a token that lacks the Checks permission. It is skipped for pull
requests from forks, where the token is read-only.

## Not here yet

Rendering, shaders, tests and assets. Each is tracked as its own piece of work
rather than promised in this file.

## License

No license is granted: copyright is retained and all rights are reserved. The
absence of a `LICENSE` file is deliberate, not an oversight.

The source is published so it can be read. Viewing and forking are all that
GitHub's terms grant on a public repository; copying, modifying, redistributing
or reusing this code needs permission first.
