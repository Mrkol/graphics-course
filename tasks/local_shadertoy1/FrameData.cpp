#include "App.hpp"

#include <cstring>

void App::updateFrameUniforms()
{
  FrameUniforms frameUniforms{
    {float(resolution.x), float(resolution.y), float(windowing.getTime()), float(gpuSamples)},
    {window->mouse.freePos.x,
     float(resolution.y) - window->mouse.freePos.y,
     is_held_down(window->mouse[MouseButton::mbLeft]) ? 1.0f : 0.0f,
     0}};

  std::memcpy(frameUniformBuffers->get().data(), &frameUniforms, sizeof(frameUniforms));
}
