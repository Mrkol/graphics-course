#include "App.hpp"

#include <cstdlib>
#include <stdexcept>

#include <etna/Etna.hpp>
#include <etna/GlobalContext.hpp>

App::App(unsigned frames)
  : framesInFlight(frames)
{
  if (const char* width = std::getenv("GRAPHICS_COURSE_WIDTH"))
    resolution.x = unsigned(std::stoul(width));

  if (const char* height = std::getenv("GRAPHICS_COURSE_HEIGHT"))
    resolution.y = unsigned(std::stoul(height));

  if (frames < 1 || frames > 3)
    throw std::invalid_argument("Frames in flight must be 1, 2 or 3");

  const char* headlessExtensions[] = {VK_KHR_SURFACE_EXTENSION_NAME};
  auto extensions = remote.enabled() ? std::span<const char*>(headlessExtensions)
                                     : windowing.getRequiredVulkanInstanceExtensions();
  std::vector<const char*> deviceExtensions{VK_KHR_SWAPCHAIN_EXTENSION_NAME};

  etna::initialize(
    etna::InitParams{
      .applicationName = "Local Shadertoy",
      .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
      .instanceExtensions = extensions,
      .deviceExtensions = deviceExtensions,
      .physicalDeviceIndexOverride = course_utils::selectedGpu(),
      .numFramesInFlight = framesInFlight,
    });

  spdlog::info("Vulkan initialized");

  auto& context = etna::get_context();
  frameCommands = context.createPerFrameCmdMgr();
  remote.describeDevice(context.getPhysicalDevice());

  window = windowing.createWindow(OsWindow::CreateInfo{.resolution = resolution});

  if (remote.enabled())
    remoteImage = context.createImage(
      {.extent = {resolution.x, resolution.y, 1},
       .name = "remote toy output",
       .format = vk::Format::eR8G8B8A8Unorm,
       .imageUsage = vk::ImageUsageFlagBits::eColorAttachment |
         vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eTransferSrc});
  else
  {
    swapchain = context.createWindow({.surface = window->createVkSurface(context.getInstance())});
    spdlog::info("Window created; creating swapchain");

    auto [width, height] = swapchain->recreateSwapchain(
      {.resolution = {resolution.x, resolution.y},
       .vsync = useVsync,
       .numFramesInFlight = framesInFlight});
    resolution = {width, height};
  }

  frameUniformBuffers.emplace(context.getMainWorkCount(), [&](std::size_t) {
    return context.createBuffer(
      etna::Buffer::CreateInfo{
        .size = sizeof(FrameUniforms),
        .bufferUsage = vk::BufferUsageFlagBits::eUniformBuffer,
        .memoryUsage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
        .allocationCreate =
          VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .name = "toy constants per in-flight frame",
      });
  });

  allocateImages();
  loadShaders();

  spdlog::info("Shaders loaded; initializing GUI");

  gui = std::make_unique<ImGuiRenderer>(
    remote.enabled() ? remoteImage.getFormat() : swapchain->getCurrentFormat());

  if (!remote.enabled())
    ImGuiRenderer::enableImGuiForWindow(window->native());
}

App::~App()
{
  ETNA_CHECK_VK_RESULT(etna::get_context().getDevice().waitIdle());
}
