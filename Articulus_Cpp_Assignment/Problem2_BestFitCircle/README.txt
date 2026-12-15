ARTICULUS - PROBLEM 2: BEST-FIT CIRCLE

Files:
  main.cpp
  Canvas.h / Canvas.cpp
  MyCanvas.h / MyCanvas.cpp
  CircleFitter.h / CircleFitter.cpp

Build in MSYS2 UCRT64 terminal:
  g++ -std=c++11 main.cpp Canvas.cpp MyCanvas.cpp CircleFitter.cpp -o Problem2.exe -lfreeglut -lopengl32 -lglu32 -lwinmm

Run:
  ./Problem2.exe

Controls:
  Left-click a gray grid point to select it (blue).
  Left-click a blue point again to deselect it (gray).
  Press G to calculate and display the best-fit circle.
  Press C to clear all points and remove the circle.
  Press ESC to exit.

Algorithm:
  The fitting module uses algebraic least-squares circle fitting:
  x^2 + y^2 + A*x + B*y + C = 0.
  It accumulates the 3x3 normal equations and solves them with
  Gaussian elimination and partial pivoting. The center and radius
  are recovered from A, B and C. Coordinates are centered around
  their mean before solving to improve numerical stability.

Validation:
  Fewer than 3 points are rejected. Singular/near-singular systems,
  non-positive radius squared and non-finite results are rejected.
  The fitting module does not call OpenGL functions.

Note:
  This is a separate executable and does not modify Problem 1.
