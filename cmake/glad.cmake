# (from ogi_demos) TARGET FIRST, DIRECTORY AFTER. a dependency is a TARGET : when a parent
# project already provides glad, that one wins and nothing is brought
# twice ; otherwise we bring it from the vendored archive ; and when the
# archive is missing too, the configure refuses by name instead of
# failing later on an unknown target
if(NOT TARGET glad)
    # the vendored archives are resolved from THIS file, never from the top
    # level project : the repo root is cmake/..
    get_filename_component(IMMCP_DEMO_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR}/.. ABSOLUTE)
    if(NOT EXISTS ${IMMCP_DEMO_ROOT_DIR}/3rdparty/libs/glad.tar.gz)
        message(FATAL_ERROR "the glad target is missing and its vendored archive is not at ${IMMCP_DEMO_ROOT_DIR}/3rdparty/libs/glad.tar.gz")
    endif()

    FetchContent_Declare(glad
        URL ${IMMCP_DEMO_ROOT_DIR}/3rdparty/libs/glad.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(glad)

    add_library(glad STATIC
        ${glad_SOURCE_DIR}/src/glad.c
        ${glad_SOURCE_DIR}/include/glad/glad.h
    )

    target_include_directories(glad PUBLIC
        ${glad_SOURCE_DIR}/include
    )

    set_target_properties(glad PROPERTIES FOLDER 3rdparty)
endif()
