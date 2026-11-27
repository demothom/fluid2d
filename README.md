# fluid2d

Legacy 2D fluid simulation application recovered from `fluid.zip`. The project uses a Qt desktop interface with OpenGL framebuffer passes and GLSL shaders for advection, force application, pressure projection, density display, and velocity visualization.

## Contents

- `src/fluid.pro` — Qt qmake project file.
- `src/main.cpp`, `src/mainwindow.*`, `src/glwidget.*` — application entry point, UI, and simulation renderer.
- `src/*.frag`, `src/*.vert` — GLSL shader passes.

## Build status

The source has not been built or run. The project file requests Qt Core, GUI, and OpenGL modules and links `glew32.lib`. It also references `fluid.qrc`, which is not present in the supplied ZIP; the shaders are loaded through Qt resource paths, so the archive is incomplete for a build as-is. `qmake` was not found on `PATH` during inspection.

## Provenance

Several source files cite NVIDIA GPU Gems, Chapter 38 as conceptual inspiration; the implementation is independently written. No license file is included.

## Next steps

- Review the source provenance and applicable publication rights.
- Determine whether the missing Qt resource collection file can be recovered or recreated.
- Confirm the required Qt, OpenGL, and GLEW versions before attempting a build.
