API reference
=============

Shared C++ runtime
------------------

``common/tutorial_runtime.hpp`` supplies:

* ``tutorial::initialize()`` — GLFW initialization, error callbacks and platform hints.
* ``tutorial::load_gl(window)`` — load driver entry points with GLFW.
* ``tutorial::running(window)`` — window-close and optional fixed-frame limits.
* ``tutorial::present(window)`` — swap buffers and optionally capture a PPM.
* ``tutorial::capture_ppm(window, path)`` — capture the back buffer in top-down row order.

The environment variables ``OPENGL_TUTORIAL_HEADLESS``, ``OPENGL_TUTORIAL_FRAMES`` and ``OPENGL_TUTORIAL_CAPTURE`` enable reproducible rendering runs.

glTF data
---------

``tutorial::gltf::attributes(document, accessor, data)`` decodes scalar/vector attributes with stride, offsets and integer normalization. ``tutorial::gltf::indices(...)`` accepts unsigned index components. Invalid bounds, sparse accessors and external buffers beyond buffer zero are rejected. The course model loader expects positions, normals and UVs.
