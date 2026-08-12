cmake_minimum_required(VERSION 3.20)

project(COMP371_Assignment3_OpenGL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(COMP371_Assignment3
    src/main.cpp
    src/OBJLoader.cpp
    include/OBJLoader.h
    include/InputBindings.h
)

target_include_directories(COMP371_Assignment3
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(WIN32)
    # Match the self-contained Assignment 2 libs/ layout.
    set(LIBS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/libs")

    foreach(required_file
        "${LIBS_DIR}/glew/include/GL/glew.h"
        "${LIBS_DIR}/glew/lib/x64/glew32.lib"
        "${LIBS_DIR}/glew/bin/x64/glew32.dll"
        "${LIBS_DIR}/glfw/include/GLFW/glfw3.h"
        "${LIBS_DIR}/glfw/lib/x64/glfw3dll.lib"
        "${LIBS_DIR}/glfw/lib/x64/glfw3.dll"
        "${LIBS_DIR}/glm/glm/glm.hpp"
    )
        if(NOT EXISTS "${required_file}")
            message(FATAL_ERROR
                "Vendored libraries are missing.\n"
                "Run tools/setup_libs.ps1 once, then configure CMake again.\n"
                "Missing: ${required_file}")
        endif()
    endforeach()

    target_include_directories(COMP371_Assignment3
        PRIVATE
            "${LIBS_DIR}/glew/include"
            "${LIBS_DIR}/glfw/include"
            "${LIBS_DIR}/glm"
    )

    target_link_directories(COMP371_Assignment3
        PRIVATE
            "${LIBS_DIR}/glew/lib/x64"
            "${LIBS_DIR}/glfw/lib/x64"
    )

    target_compile_definitions(COMP371_Assignment3
        PRIVATE
            _CRT_SECURE_NO_WARNINGS
            GLM_ENABLE_EXPERIMENTAL
    )

    target_link_libraries(COMP371_Assignment3
        PRIVATE
            glew32
            glfw3dll
            opengl32
    )

    add_custom_command(TARGET COMP371_Assignment3 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LIBS_DIR}/glew/bin/x64/glew32.dll"
            "$<TARGET_FILE_DIR:COMP371_Assignment3>/glew32.dll"

        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LIBS_DIR}/glfw/lib/x64/glfw3.dll"
            "$<TARGET_FILE_DIR:COMP371_Assignment3>/glfw3.dll"

        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:COMP371_Assignment3>/assets"
    )
else()
    # Non-Windows fallback for development only.
    find_package(OpenGL REQUIRED)
    find_package(GLEW REQUIRED)
    find_package(glfw3 CONFIG REQUIRED)
    find_package(glm CONFIG REQUIRED)

    target_link_libraries(COMP371_Assignment3
        PRIVATE
            OpenGL::GL
            GLEW::GLEW
            glfw
            glm::glm
    )
endif()

if(MSVC)
    target_compile_options(COMP371_Assignment3 PRIVATE /W4 /permissive-)
else()
    target_compile_options(COMP371_Assignment3 PRIVATE -Wall -Wextra -Wpedantic)
endif()
