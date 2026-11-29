# (from ogi_demos) TARGET FIRST, DIRECTORY AFTER. a dependency is a TARGET : when a parent
# project already provides glfw, that one wins and nothing is brought
# twice ; otherwise we bring it from the vendored archive ; and when the
# archive is missing too, the configure refuses by name instead of
# failing later on an unknown target
if(NOT TARGET glfw)
    # the vendored archives are resolved from THIS file, never from the top
    # level project : the repo root is cmake/..
    get_filename_component(IMMCP_DEMO_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR}/.. ABSOLUTE)
    if(NOT EXISTS ${IMMCP_DEMO_ROOT_DIR}/3rdparty/libs/glfw.tar.gz)
        message(FATAL_ERROR "the glfw target is missing and its vendored archive is not at ${IMMCP_DEMO_ROOT_DIR}/3rdparty/libs/glfw.tar.gz")
    endif()

    # GLFW Options
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

    # Detect if we're in a CI environment or if X11 is not available
    if(NOT DEFINED GLFW_BUILD_X11)
        set(GLFW_BUILD_X11 ON)
    endif()
    if(NOT DEFINED GLFW_BUILD_WAYLAND)
        set(GLFW_BUILD_WAYLAND OFF)
    endif()
    set(GLFW_BUILD_WAYLAND ${GLFW_BUILD_WAYLAND} CACHE BOOL "" FORCE)
    set(GLFW_BUILD_X11 ${GLFW_BUILD_X11} CACHE BOOL "" FORCE)

    FetchContent_Declare(glfw
        URL ${IMMCP_DEMO_ROOT_DIR}/3rdparty/libs/glfw.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(glfw)
    set_target_properties(glfw PROPERTIES FOLDER 3rdparty)
    if(TARGET update_mappings)
        set_target_properties(update_mappings PROPERTIES FOLDER 3rdparty)
    endif()
endif()
