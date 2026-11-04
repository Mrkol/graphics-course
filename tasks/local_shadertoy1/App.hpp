#pragma once

#include <memory>
#include <optional>

#include <glm/glm.hpp>

#include <etna/ComputePipeline.hpp>
#include <etna/Buffer.hpp>
#include <etna/GpuSharedResource.hpp>
#include <etna/PerFrameCmdMgr.hpp>
#include <etna/Window.hpp>

#include <gui/ImGuiRenderer.hpp>
#include <wsi/OsWindowingManager.hpp>
#include <render_utils/RemoteSession.hpp>

class App
{
public:
  static constexpr unsigned defaultFramesInFlight = 1;

  explicit App(unsigned frames = defaultFramesInFlight);
  ~App();

  void run();

private:
  struct alignas(16) FrameUniforms
  {
    glm::vec4 resolutionTime;
    glm::vec4 mouse;
  };

  const unsigned framesInFlight;

  void drawFrame();
  bool drawGui();
  void updateFrameUniforms();

  void recordSceneCommands(vk::CommandBuffer commandBuffer);
  void recordPresentationCommands(
    vk::CommandBuffer commandBuffer, vk::Image image, vk::ImageView view);

  void allocateImages();
  void loadShaders();
  void reloadShaders();

  course_utils::RemoteSession remote;
  etna::Image remoteImage;

  OsWindowingManager windowing;
  std::unique_ptr<OsWindow> window;

  glm::uvec2 resolution{1280, 720};
  bool useVsync = true;
  int cpuWorkMilliseconds = 0;
  int gpuSamples = 1;

  std::unique_ptr<etna::Window> swapchain;
  std::unique_ptr<etna::PerFrameCmdMgr> frameCommands;
  std::unique_ptr<ImGuiRenderer> gui;

  std::optional<etna::GpuSharedResource<etna::Buffer>> frameUniformBuffers;
  etna::Image renderTarget;
  etna::ComputePipeline computePipeline;
};
