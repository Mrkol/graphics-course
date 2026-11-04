#include "App.hpp"

#include <etna/GlobalContext.hpp>

void App::allocateImages()
{
  auto& context = etna::get_context();

  renderTarget = context.createImage(
    {.extent = {resolution.x, resolution.y, 1},
     .name = "compute output",
     .format = vk::Format::eR8G8B8A8Unorm,
     .imageUsage = vk::ImageUsageFlagBits::eStorage | vk::ImageUsageFlagBits::eTransferSrc |
       vk::ImageUsageFlagBits::eColorAttachment});
}
