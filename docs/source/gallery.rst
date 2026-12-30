Examples and gallery
====================

Pastel torus
------------

.. figure:: ../../examples/results/instancing.gif
   :alt: GPU-rendered orbiting torus of 1800 pastel octahedra
   :width: 100%

   Actual OpenGL frames, captured as PPM and annotated with Pillow. The vertex shader calculates instance positions, palette and oscillation. An orbiting perspective camera and depth-tested triangles reveal the topology. The mesh is reused across 1,800 instances in one draw call.

.. code-block:: bash

   cmake --build build --target pastel_showcase
   pip install pillow
   python tools/render_gallery.py

The animation is deterministic for a fixed frame count. The driver determines the available multisampling configuration and actual performance.
