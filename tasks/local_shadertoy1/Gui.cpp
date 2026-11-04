#include "App.hpp"

#include <imgui.h>

bool App::drawGui()
{
  gui->nextFrame();
  ImGui::NewFrame();

  ImGui::Begin("Shadertoy / profiling");
  ImGui::Text("B: recompile shaders; drag left mouse: orbit");

  ImGui::SliderInt("CPU work (ms)", &cpuWorkMilliseconds, 0, 30);
  ImGui::SliderInt("GPU samples", &gpuSamples, 1, 32);
  bool recreate = ImGui::Checkbox("VSync", &useVsync);

  ImGui::Text("%.2f ms/frame", 1000.0f / ImGui::GetIO().Framerate);
  ImGui::End();

  ImGui::Render();

  return recreate;
}
