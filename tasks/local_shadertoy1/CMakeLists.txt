add_executable(local_shadertoy1
  main.cpp
  App.cpp
  Images.cpp
  Shaders.cpp
  Gui.cpp
  FrameData.cpp
  RenderPasses.cpp
  Presentation.cpp
  Frame.cpp
)
target_link_libraries(local_shadertoy1 PRIVATE glfw etna glm::glm wsi gui render_utils)
target_compile_definitions(local_shadertoy1 PRIVATE
  TOY_SHADERS_ROOT="${CMAKE_CURRENT_BINARY_DIR}/shaders/"
  TOY_BUILD_ROOT="${CMAKE_BINARY_DIR}"
  TOY_SHADER_TARGET="local_shadertoy1_shaders")
target_add_shaders(local_shadertoy1
  shaders/toy.comp
)
