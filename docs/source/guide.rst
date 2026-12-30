User guide
==========

Installation and first render
-----------------------------

Install CMake 3.18+, a C++17 toolchain, GLFW 3.3+ and a compatible OpenGL driver.

.. code-block:: bash

   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build --parallel
   cmake --build build --target run_lesson_07

Use the original Windows solutions if desired. CMake compiles a single shared GLAD 3.3 loader. Each lesson executes from its source directory to resolve the original relative resource paths.

Lesson path
-----------

* 00–07: window, buffers, shaders, textures and 3D.
* 08–15: camera, lighting, models, depth and stencil.
* 16–22: culling, transparency, framebuffers, skyboxes, geometry shaders, instancing and anti-aliasing.
* 23–30: Blinn–Phong, gamma, shadows, normal and parallax mapping, HDR and bloom.
* ImGui and OpenGL 4.6 DSA examples have separate build targets.

Use ``-DBUILD_DSA=OFF`` on platforms without OpenGL 4.6 if the examples are unnecessary. macOS drivers support up to OpenGL 4.1. The original course is credited to `Victor Gordan <https://github.com/VictorGordan/opengl-tutorials>`_.
