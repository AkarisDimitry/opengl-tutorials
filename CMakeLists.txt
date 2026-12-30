cmake_minimum_required(VERSION 3.18)
project(OpenGLTutorials LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
include(CTest)

option(BUILD_DSA "Build the OpenGL 4.6 Direct State Access lessons" ON)
option(BUILD_IMGUI "Build the Dear ImGui tutorial" ON)
set(OPENGL_TUTORIALS_GLFW_LIBRARY "" CACHE FILEPATH "Optional explicit path to a compatible GLFW library")

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG QUIET)
if(TARGET glfw)
    set(TUTORIAL_GLFW glfw)
elseif(TARGET glfw3::glfw)
    set(TUTORIAL_GLFW glfw3::glfw)
else()
    if(NOT OPENGL_TUTORIALS_GLFW_LIBRARY)
        find_library(OPENGL_TUTORIALS_GLFW_LIBRARY NAMES glfw glfw3)
    endif()
    if(NOT OPENGL_TUTORIALS_GLFW_LIBRARY)
        message(FATAL_ERROR "Install GLFW 3.3+ or set OPENGL_TUTORIALS_GLFW_LIBRARY to its library file")
    endif()
    add_library(tutorial_glfw UNKNOWN IMPORTED)
    set_target_properties(tutorial_glfw PROPERTIES IMPORTED_LOCATION "${OPENGL_TUTORIALS_GLFW_LIBRARY}")
    set(TUTORIAL_GLFW tutorial_glfw)
endif()

# All 3.3 tutorial copies contain identical GLAD source and headers. Compile
# the loader once for CMake builds while keeping the original VS solutions.
set(GLAD33_DIR "${CMAKE_CURRENT_SOURCE_DIR}/YoutubeOpenGL 1 - Create Window")
add_library(tutorial_glad33 STATIC "${GLAD33_DIR}/glad.c")
target_include_directories(tutorial_glad33 PUBLIC "${GLAD33_DIR}/Libraries/include")
target_link_libraries(tutorial_glad33 PUBLIC ${CMAKE_DL_LIBS} OpenGL::GL)

function(add_tutorial target directory include_dir loader)
    file(GLOB sources CONFIGURE_DEPENDS "${directory}/*.cpp")
    add_executable(${target} ${sources} ${ARGN})
    target_include_directories(${target} PRIVATE "${directory}/${include_dir}")
    target_compile_definitions(${target} PRIVATE
        GLFW_INCLUDE_NONE
        TUTORIAL_SOURCE_DIR="${directory}"
        GL_SILENCE_DEPRECATION
    )
    target_link_libraries(${target} PRIVATE ${loader} ${TUTORIAL_GLFW})
    set_target_properties(${target} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${directory}")
    add_custom_target(run_${target}
        COMMAND $<TARGET_FILE:${target}>
        WORKING_DIRECTORY "${directory}"
        DEPENDS ${target}
        USES_TERMINAL
    )
    if(BUILD_TESTING AND NOT target MATCHES "^dsa")
        add_test(NAME smoke_${target} COMMAND $<TARGET_FILE:${target}>)
        set_tests_properties(smoke_${target} PROPERTIES
            WORKING_DIRECTORY "${directory}"
            ENVIRONMENT "OPENGL_TUTORIAL_HEADLESS=1;OPENGL_TUTORIAL_FRAMES=2"
            TIMEOUT 30
        )
    endif()
endfunction()

file(GLOB lesson_directories LIST_DIRECTORIES true "${CMAKE_CURRENT_SOURCE_DIR}/YoutubeOpenGL *")
foreach(directory IN LISTS lesson_directories)
    get_filename_component(title "${directory}" NAME)
    string(REGEX MATCH "YoutubeOpenGL ([0-9]+)" matched "${title}")
    set(number "${CMAKE_MATCH_1}")
    if(number LESS 10)
        set(number "0${number}")
    endif()
    set(target "lesson_${number}")
    if(title MATCHES "starting code")
        string(APPEND target "_start")
    endif()
    add_tutorial(${target} "${directory}" Libraries/include tutorial_glad33)
endforeach()

if(BUILD_IMGUI)
    set(imgui_dir "${CMAKE_CURRENT_SOURCE_DIR}/ImGUI GLFW Tutorial")
    file(GLOB imgui_sources CONFIGURE_DEPENDS "${imgui_dir}/imgui/*.cpp")
    add_tutorial(imgui_tutorial "${imgui_dir}" Libraries/include tutorial_glad33 ${imgui_sources})
    target_include_directories(imgui_tutorial PRIVATE "${imgui_dir}/imgui")
    target_compile_definitions(imgui_tutorial PRIVATE IMGUI_IMPL_OPENGL_LOADER_GLAD)
endif()

if(BUILD_DSA)
    foreach(variant IN ITEMS DSA non-DSA)
        set(directory "${CMAKE_CURRENT_SOURCE_DIR}/Direct State Access (DSA)/${variant}")
        string(REPLACE "-" "_" name "${variant}")
        string(TOLOWER "${name}" name)
        add_library(glad_${name} STATIC "${directory}/glad.c")
        target_include_directories(glad_${name} PUBLIC "${directory}/libraries/include")
        target_link_libraries(glad_${name} PUBLIC ${CMAKE_DL_LIBS} OpenGL::GL)
        add_tutorial(dsa_${name} "${directory}" libraries/include glad_${name})
    endforeach()
endif()

if(BUILD_TESTING)
    add_executable(test_gltf_accessors tests/gltf_accessors.cpp)
    target_include_directories(test_gltf_accessors PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/YoutubeOpenGL 13 - Model Loading/Libraries/include")
    add_test(NAME gltf_accessors COMMAND test_gltf_accessors)
endif()

add_tutorial(pastel_showcase "${CMAKE_CURRENT_SOURCE_DIR}/examples" . tutorial_glad33)
target_include_directories(pastel_showcase PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/YoutubeOpenGL 7 - Going 3D/Libraries/include")
