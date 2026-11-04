#include "App.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

#include <etna/Etna.hpp>
#include <etna/GlobalContext.hpp>
#include <etna/Profiling.hpp>

#include <render_utils/ImageReadback.hpp>

void App::run()
{
  unsigned frameCount = 0;
  unsigned limit = std::getenv("GRAPHICS_COURSE_FRAME_LIMIT")
    ? unsigned(std::stoul(std::getenv("GRAPHICS_COURSE_FRAME_LIMIT")))
    : 0;

  while (!window->isBeingClosed())
  {
    if (!remote.enabled())
      windowing.poll();

    if (window->keyboard[KeyboardKey::kEscape] == ButtonState::Falling)
      window->askToClose();

    if (window->keyboard[KeyboardKey::kB] == ButtonState::Falling)
      reloadShaders();

    drawFrame();
    FrameMark;

    if (limit && ++frameCount >= limit)
      break;
  }

  ETNA_CHECK_VK_RESULT(etna::get_context().getDevice().waitIdle());

  if (const char* screenshot = std::getenv("GRAPHICS_COURSE_SCREENSHOT"))
    saveImagePpm(renderTarget, screenshot, false);

  if (limit)
    std::cout << "Rendered " << frameCount << " frames\n";
}

void App::drawFrame()
{
  ZoneScoped;

  auto commandBuffer = remote.enabled() ? remote.beginCommands() : frameCommands->acquireNext();
  etna::begin_frame();
  auto next = remote.enabled() ? decltype(swapchain->acquireNext()){} : swapchain->acquireNext();

  if (remote.enabled())
  {
    next.emplace();
    next->image = remoteImage.get();
    next->view = remoteImage.getView({});
    remote.input(*window, resolution, 1.0f / 30.0f);
  }

  if (next)
  {
    auto [image, view, available, present] = *next;

    bool recreate = drawGui();

    updateFrameUniforms();

    ETNA_CHECK_VK_RESULT(commandBuffer.begin(vk::CommandBufferBeginInfo{}));
    {
      ETNA_PROFILE_GPU(commandBuffer, toyFrame);

      if (cpuWorkMilliseconds)
      {
        ZoneScopedN("Artificial CPU work");
        std::this_thread::sleep_for(std::chrono::milliseconds(cpuWorkMilliseconds));
      }

      recordSceneCommands(commandBuffer);
      recordPresentationCommands(commandBuffer, image, view);
    }
    ETNA_CHECK_VK_RESULT(commandBuffer.end());

    if (remote.enabled())
    {
      remote.submit(commandBuffer);
      remote.publish(remoteImage);
    }
    else
    {
      auto done =
        frameCommands->submit(std::move(commandBuffer), std::move(available), std::move(present));

      if (!swapchain->present(std::move(done), view) || recreate)
        next = std::nullopt;
    }
  }

  etna::end_frame();

  if (!remote.enabled() && !next && window->getResolution() != glm::uvec2(0))
  {
    auto& context = etna::get_context();
    ETNA_CHECK_VK_RESULT(context.getDevice().waitIdle());

    auto [width, height] = swapchain->recreateSwapchain(
      {.resolution = {resolution.x, resolution.y},
       .vsync = useVsync,
       .numFramesInFlight = unsigned(frameCommands->getCmdBufferCount())});
    resolution = {width, height};
    allocateImages();
  }
}
