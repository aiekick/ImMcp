# dear imgui (submodule 3rdparty/imgui, docking branch) and its glfw + opengl3 backends, in one static target named imgui
# (the name ImMcp expects : it builds this target with IMGUI_ENABLE_TEST_ENGINE)
get_filename_component(IMMCP_DEMO_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR}/.. ABSOLUTE)
set(IMGUI_DIR ${IMMCP_DEMO_ROOT_DIR}/3rdparty/imgui)
if(NOT EXISTS ${IMGUI_DIR}/imgui.cpp)
    message(FATAL_ERROR "imgui is missing at ${IMGUI_DIR} : git submodule update --init")
endif()

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw)
if (UNIX AND NOT APPLE)
    # the glfw backend of the docking branch calls the Xlib itself (GLFW_EXPOSE_NATIVE_X11 : the window type of the viewports)
    find_package(X11 REQUIRED)
    target_link_libraries(imgui PUBLIC X11::X11)
endif()
set_target_properties(imgui PROPERTIES FOLDER 3rdparty)
