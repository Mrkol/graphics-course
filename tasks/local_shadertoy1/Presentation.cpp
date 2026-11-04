#include "App.hpp"

#include <array>

#include <etna/Etna.hpp>
#include <etna/Profiling.hpp>

#include <imgui.h>

void App::recordPresentationCommands(
  vk::CommandBuffer commandBuffer, vk::Image image, vk::ImageView view)
{
  etna::set_state(
    commandBuffer,
    renderTarget.get(),
    vk::PipelineStageFlagBits2::eBlit,
    vk::AccessFlagBits2::eTransferRead,
    vk::ImageLayout::eTransferSrcOptimal,
    vk::ImageAspectFlagBits::eColor);
  etna::set_state(
    commandBuffer,
    image,
    vk::PipelineStageFlagBits2::eBlit,
    vk::AccessFlagBits2::eTransferWrite,
    vk::ImageLayout::eTransferDstOptimal,
    vk::ImageAspectFlagBits::eColor);

  etna::flush_barriers(commandBuffer);

  vk::ImageBlit region{
    .srcSubresource = {vk::ImageAspectFlagBits::eColor, 0, 0, 1},
    .srcOffsets =
      std::array{vk::Offset3D{0, 0, 0}, vk::Offset3D{int(resolution.x), int(resolution.y), 1}},
    .dstSubresource = {vk::ImageAspectFlagBits::eColor, 0, 0, 1},
    .dstOffsets =
      std::array{vk::Offset3D{0, 0, 0}, vk::Offset3D{int(resolution.x), int(resolution.y), 1}}};

  vk::MemoryBarrier2 acquireDependency{
    .srcStageMask = vk::PipelineStageFlagBits2::eColorAttachmentOutput,
    .dstStageMask = vk::PipelineStageFlagBits2::eBlit};
  commandBuffer.pipelineBarrier2(
    vk::DependencyInfo{.memoryBarrierCount = 1, .pMemoryBarriers = &acquireDependency});

  commandBuffer.blitImage(
    renderTarget.get(),
    vk::ImageLayout::eTransferSrcOptimal,
    image,
    vk::ImageLayout::eTransferDstOptimal,
    {region},
    vk::Filter::eNearest);

  gui->render(
    commandBuffer, {{0, 0}, {resolution.x, resolution.y}}, image, view, ImGui::GetDrawData());

  if (!remote.enabled())
    etna::set_state(
      commandBuffer,
      image,
      vk::PipelineStageFlagBits2::eColorAttachmentOutput,
      {},
      vk::ImageLayout::ePresentSrcKHR,
      vk::ImageAspectFlagBits::eColor);

  etna::flush_barriers(commandBuffer);
  ETNA_READ_BACK_GPU_PROFILING(commandBuffer);
}
