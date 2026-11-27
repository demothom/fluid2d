# fluid2d

Legacy 2D fluid simulation application that uses a Qt desktop interface with OpenGL framebuffer passes and GLSL shaders for advection, force application, pressure projection, density display, and velocity visualization.

## Contents

- `src/fluid.pro` — Qt qmake project file.
- `src/main.cpp`, `src/mainwindow.*`, `src/glwidget.*` — application entry point, UI, and simulation renderer.
- `src/*.frag`, `src/*.vert` — GLSL shader passes.

