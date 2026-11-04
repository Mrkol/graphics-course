#include "App.hpp"

#include <etna/Etna.hpp>
#include <iostream>

int main(int argc, char** argv)
{
  int result = 0;

  try
  {
    App app(argc > 1 ? unsigned(std::stoul(argv[1])) : App::defaultFramesInFlight);
    app.run();
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    result = 1;
  }

  if (etna::is_initilized())
    etna::shutdown();

  return result;
}
