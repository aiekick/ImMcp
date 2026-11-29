cmake_minimum_required(VERSION 3.20)

# the demo of ImMcp : a minimal glfw + opengl3 dear imgui app with its MCP server, and the tests of ImMcp
# branch demo of the ImMcp repository ; the lib itself is the submodule 3rdparty/ImMcp (branch master)
project(ImMcpDemo C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(USE_TESTS "Build the tests of ImMcp" ON)

include(FetchContent)
include(cmake/glad.cmake)   # vendored archive 3rdparty/libs/glad.tar.gz
include(cmake/glfw.cmake)   # vendored archive 3rdparty/libs/glfw.tar.gz
include(cmake/imgui.cmake)  # submodule 3rdparty/imgui

# ImMcp, its capture reads the opengl framebuffer of the demo
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/ImMcp)
target_compile_definitions(immcp PRIVATE -DCUSTOM_IMMCP_GPU_PROVIDER_INCLUDE="${CMAKE_CURRENT_SOURCE_DIR}/src/OpenGLMcpGpuProvider.hpp")
target_link_libraries(immcp PRIVATE glad)

add_executable(ImMcpDemo
    src/main.cpp
    src/OpenGLMcpGpuProvider.hpp
)
target_link_libraries(ImMcpDemo PRIVATE immcp imgui glfw glad)

if (USE_TESTS)
    enable_testing()
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/tests)
endif()
