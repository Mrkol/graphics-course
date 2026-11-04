#include "App.hpp"

#include <etna/Etna.hpp>
#include <etna/Profiling.hpp>
#include <etna/RenderTargetStates.hpp>

#include <render_utils/DescriptorSet.hpp>

void App::recordSceneCommands(vk::CommandBuffer commandBuffer)
{
  auto set = course_utils::descriptorSet(
    etna::get_shader_program("toy_compute").getDescriptorLayoutId(0),
    commandBuffer,
    {{0, frameUniformBuffers->get().genBinding()},
     {1, renderTarget.genBinding({}, vk::ImageLayout::eGeneral)}});

  commandBuffer.bindPipeline(vk::PipelineBindPoint::eCompute, computePipeline.getVkPipeline());
  commandBuffer.bindDescriptorSets(
    vk::PipelineBindPoint::eCompute,
    computePipeline.getVkPipelineLayout(),
    0,
    {set.getVkSet()},
    {});

  etna::flush_barriers(commandBuffer);
  commandBuffer.dispatch((resolution.x + 7) / 8, (resolution.y + 7) / 8, 1);
}
