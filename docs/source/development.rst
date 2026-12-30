Development
===========

Build and test
--------------

.. code-block:: bash

   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build --parallel
   ctest --test-dir build --output-on-failure
   pip install sphinx sphinx-rtd-theme
   sphinx-build -W -b html docs/source docs/_build/html

Linux CI uses Mesa with Xvfb for finite-frame rendering smoke tests. The GL4.6 lessons are compiled but require suitable hardware for runtime testing. The independent accessor test covers packed/interleaved data, normalization, unsigned indices and invalid bounds. The upstream lesson and vendor structure is retained.
