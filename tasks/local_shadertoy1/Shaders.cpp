#include "App.hpp"

#include <cstdlib>

#include <etna/Etna.hpp>
#include <etna/GlobalContext.hpp>
#include <etna/PipelineManager.hpp>

void App::loadShaders()
{
  auto& pipelineManager = etna::get_context().getPipelineManager();

  etna::create_program("toy_compute", {TOY_SHADERS_ROOT "toy.comp.spv"});
  computePipeline = pipelineManager.createComputePipeline("toy_compute", {});
}

void App::reloadShaders()
{
  if (std::system("cmake --build \"" TOY_BUILD_ROOT "\" --target " TOY_SHADER_TARGET) == 0)
  {
    ETNA_CHECK_VK_RESULT(etna::get_context().getDevice().waitIdle());
    etna::reload_shaders();
  }
}
