// A self-contained introduction to instanced geometry and procedural color.
#include "../common/tutorial_runtime.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace
{
constexpr int instances = 1800;
constexpr int width = 960;
constexpr int height = 540;
constexpr float pi = 3.14159265358979323846f;

const char* vertex_source = R"GLSL(
#version 330 core
layout(location = 0) in vec3 position;
uniform mat4 viewProjection;
uniform float phase;
out vec3 color;
out vec3 normal;
void main()
{
    float id = float(gl_InstanceID);
    float u = id * 6.28318530718 / 120.0;
    float v = floor(id / 120.0) * 6.28318530718 / 15.0;
    float twist = v + 3.0 * u + 0.45 * sin(phase + u * 2.0);
    float radius = 1.75 + 0.63 * cos(twist);
    vec3 center = vec3(radius * cos(u), 0.63 * sin(twist), radius * sin(u));
    center.y += 0.18 * sin(5.0 * u + phase);
    float scale = 0.042 + 0.013 * (1.0 + sin(4.0 * u + 2.0 * v + phase));
    vec3 palette = 0.72 + 0.23 * cos(v + 0.7 * sin(u + phase)
                                      + vec3(0.0, 2.094, 4.188));
    color = mix(palette, vec3(0.93, 0.87, 0.98), 0.24);
    normal = normalize(position);
    gl_Position = viewProjection * vec4(center + position * scale, 1.0);
}
)GLSL";

const char* fragment_source = R"GLSL(
#version 330 core
in vec3 color;
in vec3 normal;
out vec4 outputColor;
void main()
{
    float light = max(dot(normalize(normal), normalize(vec3(-0.5, 0.9, 0.8))), 0.0);
    outputColor = vec4(color * (0.55 + 0.45 * light), 1.0);
}
)GLSL";

// Octahedron triangles: a compact mesh reused by every instance.
const float vertices[] = {
    0,1,0, 1,0,0, 0,0,1,   0,1,0, 0,0,1, -1,0,0,
    0,1,0, -1,0,0, 0,0,-1, 0,1,0, 0,0,-1, 1,0,0,
    0,-1,0, 0,0,1, 1,0,0, 0,-1,0, -1,0,0, 0,0,1,
    0,-1,0, 0,0,-1, -1,0,0, 0,-1,0, 1,0,0, 0,0,-1
};

GLuint compile(GLenum type, const char* source)
{
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[2048]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);
        throw std::runtime_error(log);
    }
    return shader;
}

GLuint program()
{
    const GLuint vertex = compile(GL_VERTEX_SHADER, vertex_source);
    const GLuint fragment = compile(GL_FRAGMENT_SHADER, fragment_source);
    const GLuint result = glCreateProgram();
    glAttachShader(result, vertex);
    glAttachShader(result, fragment);
    glLinkProgram(result);
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    GLint ok = 0;
    glGetProgramiv(result, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[2048]{};
        glGetProgramInfoLog(result, sizeof(log), nullptr, log);
        glDeleteProgram(result);
        throw std::runtime_error(log);
    }
    return result;
}
}

int main(int argc, char** argv)
{
    std::filesystem::path capture;
    if (argc == 3 && std::string(argv[1]) == "--capture-dir")
        capture = std::filesystem::absolute(argv[2]);
    else if (argc != 1)
    {
        std::cerr << "Usage: pastel_showcase [--capture-dir DIRECTORY]\n";
        return 2;
    }
    if (!capture.empty())
        std::filesystem::create_directories(capture);
    if (!tutorial::initialize())
        return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);
    GLFWwindow* window = glfwCreateWindow(width, height, "Pastel torus | GPU instancing", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    if (!tutorial::load_gl(window))
        return 1;
    glfwSwapInterval(capture.empty() && !tutorial::frame_limit() ? 1 : 0);

    int result = 0;
    try
    {
        const auto shader = program();
        GLuint vao, vbo;
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
        glEnableVertexAttribArray(0);
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_MULTISAMPLE);
        glUseProgram(shader);
        const auto phase_location = glGetUniformLocation(shader, "phase");
        const auto camera_location = glGetUniformLocation(shader, "viewProjection");
        const int limit = tutorial::frame_limit();

        while (tutorial::running(window))
        {
            const float phase = limit ?
                2 * pi * (tutorial::frame_count() - 1) / limit :
                static_cast<float>(glfwGetTime()) * 0.55f;
            const glm::vec3 eye(5.9f * std::cos(phase), 3.4f + 0.4f * std::sin(phase),
                                5.9f * std::sin(phase));
            int framebuffer_width, framebuffer_height;
            glfwGetFramebufferSize(window, &framebuffer_width, &framebuffer_height);
            glViewport(0, 0, framebuffer_width, framebuffer_height);
            const glm::mat4 camera = glm::perspective(glm::radians(45.0f),
                float(framebuffer_width) / std::max(1, framebuffer_height), 0.1f, 30.0f)
                * glm::lookAt(eye, glm::vec3(0), glm::vec3(0, 1, 0));
            glClearColor(0.10f, 0.14f, 0.22f, 1);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            glUniformMatrix4fv(camera_location, 1, GL_FALSE, glm::value_ptr(camera));
            glUniform1f(phase_location, phase);
            glDrawArraysInstanced(GL_TRIANGLES, 0, 24, instances);
            if (!capture.empty())
            {
                std::ostringstream name;
                name << "frame-" << std::setw(4) << std::setfill('0')
                     << tutorial::frame_count() << ".ppm";
                if (!tutorial::capture_ppm(window, (capture / name.str()).string()))
                    throw std::runtime_error("Framebuffer capture failed");
            }
            tutorial::present(window);
            glfwPollEvents();
        }
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
        glDeleteProgram(shader);
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        result = 1;
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return result;
}
