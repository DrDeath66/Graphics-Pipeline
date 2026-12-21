// Graphics Pipeline — entry point.
//
// Scope of this file today: prove the toolchain and the loader work.
//  1. Ask the Vulkan loader what it supports and create/destroy an instance.
//  2. Open a window with no graphics API bound to it (Vulkan is driven
//     separately, not through GLFW's GL context).
// No rendering yet — the swapchain and render loop arrive with the first
// renderer target (see docs/architecture.md).

#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

namespace {

constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 720;

void onGlfwError(int code, const char* description) {
    std::fprintf(stderr, "[glfw] error %d: %s\n", code, description ? description : "(none)");
}

// vkEnumerateInstanceVersion is a 1.1-era entry point: on an older loader it is
// absent, so resolve it through the loader rather than linking to it directly.
uint32_t queryInstanceApiVersion() {
    auto fn = reinterpret_cast<PFN_vkEnumerateInstanceVersion>(
        vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceVersion"));
    if (fn == nullptr) {
        return VK_API_VERSION_1_0;
    }
    uint32_t version = VK_API_VERSION_1_0;
    if (fn(&version) != VK_SUCCESS) {
        return VK_API_VERSION_1_0;
    }
    return version;
}

// Create and destroy an instance: the cheapest end-to-end proof that headers,
// loader and driver agree with each other.
bool probeVulkan() {
    const uint32_t loaderApi = queryInstanceApiVersion();
    std::printf("vulkan: loader reports %u.%u.%u\n", VK_VERSION_MAJOR(loaderApi),
                VK_VERSION_MINOR(loaderApi), VK_VERSION_PATCH(loaderApi));

    if (VK_VERSION_MAJOR(loaderApi) < 1 || VK_VERSION_MINOR(loaderApi) < 1) {
        std::fprintf(stderr, "vulkan: 1.1 or newer is required\n");
        return false;
    }

    // Target the newest API we know how to speak, capped by what exists.
    const uint32_t requestedApi = (loaderApi < VK_API_VERSION_1_3) ? loaderApi : VK_API_VERSION_1_3;

    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Graphics Pipeline";
    appInfo.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.pEngineName = "gfx";
    appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.apiVersion = requestedApi;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    VkInstance instance = VK_NULL_HANDLE;
    const VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);
    if (result != VK_SUCCESS) {
        std::fprintf(stderr, "vulkan: vkCreateInstance failed (%d)\n", static_cast<int>(result));
        return false;
    }

    std::printf("vulkan: instance created at %u.%u\n", VK_VERSION_MAJOR(requestedApi),
                VK_VERSION_MINOR(requestedApi));

    uint32_t deviceCount = 0;
    if (vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr) == VK_SUCCESS) {
        std::printf("vulkan: %u physical device(s) visible\n", deviceCount);
    }

    vkDestroyInstance(instance, nullptr);
    return true;
}

// Opens and closes a window. Returns false if no display/server is available,
// which is the normal case on a headless machine.
bool probeWindow() {
    glfwSetErrorCallback(onGlfwError);
    if (glfwInit() == GLFW_FALSE) {
        std::fprintf(stderr, "window: glfwInit failed (headless environment?)\n");
        return false;
    }

    // Vulkan owns the surface; do not let GLFW create an OpenGL context.
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(kWindowWidth, kWindowHeight, "Graphics Pipeline", nullptr,
                                          nullptr);
    if (window == nullptr) {
        std::fprintf(stderr, "window: glfwCreateWindow failed\n");
        glfwTerminate();
        return false;
    }

    std::printf("window: %dx%d open\n", kWindowWidth, kWindowHeight);

    // TODO(scaffold): replace with the frame loop once the swapchain exists.
    while (glfwWindowShouldClose(window) == GLFW_FALSE) {
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return true;
}

}  // namespace

int main() {
    // Unbuffered so info (stdout) and error (stderr) lines interleave in order.
    std::setvbuf(stdout, nullptr, _IONBF, 0);

    const bool vulkanOk = probeVulkan();
    const bool windowOk = probeWindow();
    return (vulkanOk && windowOk) ? EXIT_SUCCESS : EXIT_FAILURE;
}
