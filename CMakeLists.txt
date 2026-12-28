cmake_minimum_required(VERSION 3.16)

project(pong
    VERSION 1.0.0
    DESCRIPTION "A simple Pong game built with C++ and Raylib"
    LANGUAGES C CXX
)

# C++ Configuration
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Must be set BEFORE add_subdirectory, so raylib builds its web backend
if(EMSCRIPTEN)
    set(PLATFORM "Web" CACHE STRING "" FORCE)
endif()

# Third-party dependencies
add_subdirectory(thirdparty/raylib)

# define MY_SOURCES to be a list of all the source files for my project
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# The executable
add_executable(${PROJECT_NAME} ${MY_SOURCES})

# Disable showing terminal on executable launch on windows
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
    if(MSVC)
        # MSVC GUI apps expect WinMain; this keeps your normal main()
        target_link_options(${PROJECT_NAME} PRIVATE
            $<$<CONFIG:Release>:/ENTRY:mainCRTStartup>)
    endif()
endif()

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/gameplay
    ${PROJECT_SOURCE_DIR}/include/entities
    ${PROJECT_SOURCE_DIR}/include/ui
    ${PROJECT_SOURCE_DIR}/thirdparty/raygui/src
    ${PROJECT_SOURCE_DIR}/thirdparty/raygui/styles
)

# Link dependencies
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

if(EMSCRIPTEN)
    # Output index.html + index.js + index.wasm + index.data
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_NAME "index"
        SUFFIX ".html"
        # Relink when the shell changes
        LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/emscripten/shell.html"
    )

    target_link_options(${PROJECT_NAME} PRIVATE
        "-sUSE_GLFW=3"
        "-sALLOW_MEMORY_GROWTH=1"
        "--shell-file=${CMAKE_CURRENT_SOURCE_DIR}/emscripten/shell.html"
        # Puts resources/ in the browser's virtual filesystem
        "SHELL:--preload-file \"${CMAKE_CURRENT_SOURCE_DIR}/resources@/resources\""
    )

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
            "${CMAKE_CURRENT_SOURCE_DIR}/emscripten/robots.txt"
            "${CMAKE_CURRENT_SOURCE_DIR}/emscripten/sitemap.xml"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    )
elseif(APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
        "-framework QuartzCore"
    )
endif()

if(NOT EMSCRIPTEN)
    # A target (not POST_BUILD) runs on every build, so edited assets are
    # copied even when no C++ file changed and nothing is relinked
    add_custom_target(copy_resources ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/resources"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/resources"
        COMMENT "Copying resources next to the executable"
    )
else()
    # Repack index.data when an existing asset changes
    file(GLOB_RECURSE RESOURCE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/resources/*")
    set_property(TARGET ${PROJECT_NAME} APPEND PROPERTY LINK_DEPENDS ${RESOURCE_FILES})
endif()