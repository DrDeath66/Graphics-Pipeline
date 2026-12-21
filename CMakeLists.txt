cmake_minimum_required(VERSION 3.24)

project(GraphicsPipeline VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()

# --- Shared compile options -------------------------------------------------
# Every target in the project links this, so warning policy lives in one place.
add_library(gfx_options INTERFACE)
target_compile_features(gfx_options INTERFACE cxx_std_20)
if(MSVC)
  target_compile_options(gfx_options INTERFACE /W4 /permissive- /utf-8)
else()
  target_compile_options(gfx_options INTERFACE -Wall -Wextra -Wpedantic -Wshadow)
endif()

# --- Dependencies -----------------------------------------------------------
# Prefer a system GLFW (fast CI, reproducible local builds); fall back to a
# pinned source checkout so a fresh clone configures without any system deps.
find_package(glfw3 3.4 CONFIG QUIET)
if(NOT glfw3_FOUND)
  message(STATUS "glfw3 3.4 not found system-wide; fetching from source")
  include(FetchContent)
  set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
  set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
  set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
  if(UNIX AND NOT APPLE)
    # Source builds of GLFW need a dev package per backend. One backend keeps the
    # dependency list short; a system GLFW package (preferred above) has both.
    set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
    set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
  endif()
  FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(glfw)
endif()

find_package(Vulkan REQUIRED)

# --- Executables ------------------------------------------------------------
add_executable(gfx_pipeline src/app/main.cpp)
target_include_directories(gfx_pipeline PRIVATE "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(gfx_pipeline PRIVATE gfx_options glfw Vulkan::Vulkan)
