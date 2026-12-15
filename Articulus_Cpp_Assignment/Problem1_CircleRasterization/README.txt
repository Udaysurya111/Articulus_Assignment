ARTICULUS - PROBLEM 1: CIRCLE RASTERIZATION

Files:
  main.cpp       Application entry point
  Canvas.h       Base canvas interface
  Canvas.cpp     OpenGL drawing helpers and GLUT event forwarding
  MyCanvas.h     Problem 1 state and event declarations
  MyCanvas.cpp   20x20 grid, mouse drag, circle rasterization and rendering

Build using MSYS2 UCRT64:
  g++ -std=c++11 main.cpp Canvas.cpp MyCanvas.cpp -o Articulus.exe -lfreeglut -lopengl32 -lglu32 -lwinmm

Run:
  ./Articulus.exe

Controls:
  Hold the LEFT mouse button, drag, then release to draw a circle.
  R resets the current circle and selected grid points.
  ESC exits.

Implementation notes:
  - The grid contains 20 rows x 20 columns (400 points).
  - The exact mouse-down coordinate is used as the circle center.
  - Radius is calculated using Euclidean distance.
  - Grid points are assigned to angular sectors; the nearest point in each
    sector is selected when it falls within the documented tolerance.
  - Inner and outer red circles use the minimum and maximum radii of the
    selected grid points.
  - This package implements Problem 1 only. Problem 2 is a separate task.

Dependency:
  MSYS2 UCRT64 FreeGLUT and the Windows OpenGL/GLU libraries.
  Do not link the old Win32 glut32.lib when building with UCRT64 GCC.
