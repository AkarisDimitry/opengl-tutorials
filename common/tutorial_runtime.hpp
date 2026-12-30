#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#ifdef TUTORIAL_SOURCE_DIR
#include <filesystem>
#endif

namespace tutorial
{
inline void report_glfw_error(int code, const char* description)
{
    std::cerr << "GLFW error " << code << ": " << description << '\n';
}

inline bool initialize()
{
#ifdef TUTORIAL_SOURCE_DIR
    try
    {
        std::filesystem::current_path(TUTORIAL_SOURCE_DIR);
    }
    catch (const std::filesystem::filesystem_error& error)
    {
        std::cerr << error.what() << '\n';
        return false;
    }
#endif
    glfwSetErrorCallback(report_glfw_error);
    if (!glfwInit())
        return false;

    // Original lessons use fixed-size projections and off-screen buffers.
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#ifdef GLFW_COCOA_RETINA_FRAMEBUFFER
    glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_FALSE);
#endif
#endif
    if (std::getenv("OPENGL_TUTORIAL_HEADLESS"))
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    return true;
}

inline bool load_gl(GLFWwindow* window)
{
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialize OpenGL functions\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return false;
    }
    return true;
}

inline int frame_limit()
{
    const char* configured = std::getenv("OPENGL_TUTORIAL_FRAMES");
    if (!configured)
        return 0;
    const long limit = std::strtol(configured, nullptr, 10);
    return limit > 0 && limit < 1000000 ? static_cast<int>(limit) : 0;
}

inline int& frame_count()
{
    static int counter = 0;
    return counter;
}

inline bool running(GLFWwindow* window)
{
    const int limit = frame_limit();
    if (glfwWindowShouldClose(window) || (limit && frame_count() >= limit))
        return false;
    ++frame_count();
    return true;
}

// A simple portable framebuffer capture. PPM avoids additional image codecs.
inline bool capture_ppm(GLFWwindow* window, const std::string& path)
{
    int width = 0, height = 0;
    glfwGetFramebufferSize(window, &width, &height);
    if (width <= 0 || height <= 0)
        return false;

    std::vector<unsigned char> pixels(static_cast<size_t>(width) * height * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadBuffer(GL_BACK);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    std::ofstream output(path, std::ios::binary);
    if (!output)
        return false;
    output << "P6\n" << width << ' ' << height << "\n255\n";
    const auto stride = static_cast<std::streamsize>(width) * 3;
    for (int row = height - 1; row >= 0; --row)
        output.write(reinterpret_cast<const char*>(pixels.data() + row * stride), stride);
    return static_cast<bool>(output);
}

inline void present(GLFWwindow* window)
{
    static bool captured = false;
    const char* path = std::getenv("OPENGL_TUTORIAL_CAPTURE");
    const int limit = frame_limit();
    if (path && !captured && (!limit || frame_count() == 0 || frame_count() == limit))
    {
        captured = capture_ppm(window, path);
        if (!captured)
            std::cerr << "Could not capture framebuffer: " << path << '\n';
    }
    glfwSwapBuffers(window);
}
}
