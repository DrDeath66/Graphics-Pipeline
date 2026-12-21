// Public umbrella header for the gfx library.
//
// Nothing here yet beyond version bookkeeping: the first real types (device,
// swapchain, pipeline) land with their own headers as they are written. Keeping
// the include/gfx/ tree from day one means downstream code and the build have a
// stable name to link against.

#pragma once

#define GFX_VERSION_MAJOR 0
#define GFX_VERSION_MINOR 1
#define GFX_VERSION_PATCH 0

namespace gfx {

inline constexpr const char* kProjectName = "Graphics Pipeline";

}  // namespace gfx
