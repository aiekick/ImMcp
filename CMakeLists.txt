cmake_minimum_required(VERSION 3.20)

project(immcp CXX)

# ImMcp : an MCP server inside a dear imgui app (see immcp.h)
# the app gives :
#  - a target named imgui : it is built with IMGUI_ENABLE_TEST_ENGINE here, its hooks are implemented by immcp_recorder.cpp
#  - optionally CUSTOM_IMMCP_GPU_PROVIDER_INCLUDE on the immcp target, for the capture tool

add_library(immcp STATIC
	immcp.cpp
	immcp.h
	immcp_cout_capture.cpp
	immcp_cout_capture.h
	immcp_gpu_provider.h
	immcp_input.cpp
	immcp_input.h
	immcp_recorder.cpp
	immcp_recorder.h
	contrib/ezMcp.hpp
)

target_include_directories(immcp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(immcp PROPERTIES CXX_STANDARD 11 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
target_compile_definitions(immcp PUBLIC IMGUI_ENABLE_TEST_ENGINE)

if (TARGET imgui)
	# imgui calls the hooks of immcp_recorder.cpp for every widget
	target_compile_definitions(imgui PRIVATE IMGUI_ENABLE_TEST_ENGINE)
	target_link_libraries(immcp PUBLIC imgui)
else()
	message(FATAL_ERROR "immcp needs a target named imgui")
endif()

if (WIN32)
	target_link_libraries(immcp PUBLIC ws2_32)  # the sockets of ezMcp
endif()
