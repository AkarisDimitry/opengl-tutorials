# OpenGL Tutorials

Cross-platform C++17 builds of the [Victor Gordan OpenGL tutorial collection](https://github.com/VictorGordan/opengl-tutorials), with a shared runtime, validated glTF accessors, automated rendering checks and an original GPU-instancing example.

Fork maintained by Juan Manuel Lombardi.

[Documentation and gallery](https://akarisdimitry.github.io/opengl-tutorials/) · [Original video lessons](https://www.youtube.com/playlist?list=PLPaoO-vpZnumdcb4tZc4x5Q-v7CkrQ6M-)

![Procedural pastel torus rendered with OpenGL](examples/results/instancing.gif)

## Installation

Install CMake 3.18+, a C++17 compiler, GLFW 3.3+, and OpenGL drivers. On Ubuntu use `sudo apt install cmake g++ libglfw3-dev libgl1-mesa-dev`; on macOS use `brew install cmake glfw`. Windows users can use the original Visual Studio projects or a CMake GLFW package.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cmake --build build --target run_lesson_07
cmake --build build --target run_pastel_showcase
```

Set `-DOPENGL_TUTORIALS_GLFW_LIBRARY=/path/to/glfw` if GLFW is available as a library without a CMake package. Set `-DBUILD_DSA=OFF` to skip the OpenGL 4.6 examples and `-DBUILD_IMGUI=OFF` to skip Dear ImGui. The numbered lessons use OpenGL 3.3. macOS supports up to OpenGL 4.1 and cannot run the 4.6 DSA lessons.

## Learning path

| Targets | Concepts |
| --- | --- |
| `lesson_00`–`lesson_07` | Window, triangles, buffers, shaders, textures, 3D |
| `lesson_08`–`lesson_15` | Camera, lighting, meshes, glTF, depth and stencil |
| `lesson_16`–`lesson_22` | Culling, blending, framebuffers, skyboxes, geometry shaders, instancing and multisampling |
| `lesson_23`–`lesson_30` | Blinn–Phong, gamma, shadows, normal and parallax maps, HDR and bloom |
| `imgui_tutorial` | Dear ImGui integration |
| `dsa_dsa`, `dsa_non_dsa` | OpenGL 4.6 direct state access |
| `pastel_showcase` | Procedural geometry, instancing and animated GPU color |

The original numbered directories, exercise files, Windows projects and shared `Resources/` remain available. Lesson 21 includes a starting-code target.

## Rendering API

The header `common/tutorial_runtime.hpp` provides `initialize()`, `load_gl(window)`, `running(window)`, `present(window)` and `capture_ppm(window, path)`. CMake establishes the correct working directory for each lesson. The glTF accessor helper reads interleaved and tightly packed scalar/vector data with bounds checking, supports normalized integer attributes, and reads unsigned byte, short and integer indices.

```bash
OPENGL_TUTORIAL_HEADLESS=1 OPENGL_TUTORIAL_FRAMES=5 \
OPENGL_TUTORIAL_CAPTURE=/tmp/lesson.ppm build/bin/lesson_07
```

The shared glTF helper supports the tutorial loader's single external buffer and rejects sparse accessors. The original example models require position, normal and texture coordinates.

## Gallery and verification

```bash
ctest --test-dir build --output-on-failure
pip install pillow
python tools/render_gallery.py
```

On a headless Linux machine with Mesa and Xvfb, run `xvfb-run -a ctest --test-dir build --output-on-failure`. Tests render two frames per standard lesson and validate interleaved, normalized, and malformed glTF data. The showcase submits 1,800 octahedron instances in one draw call, and the gallery reads the actual framebuffer. This demonstrates reduced submission overhead through instancing; performance depends on the driver and hardware.

## Credits

The original tutorial material and resources are attributed to [Victor Gordan](https://github.com/VictorGordan). The vendored dependency notices and original projects are preserved. See upstream for the original material and the video playlist.
