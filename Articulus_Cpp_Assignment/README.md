# Articulus C++ Graphics Assignment

## Project overview
This submission contains two independently runnable OpenGL/FreeGLUT programs:
1. **Problem 1 – Circle Rasterization**
2. **Problem 2 – Best-Fit Circle**


**Candidate Name:** Gummidela Uday Surya
**Assignment:** Software Engineer (C++)
**Submission Date:** 14 December 2026

## Development environment
- OS: Microsoft Windows
- Toolchain: MSYS2 UCRT64, GCC/G++
- Graphics: OpenGL, GLU and FreeGLUT
- Language standard: C++11

> Candidate name and Visual Studio version were not supplied. Add them if your submission form requires them. This project was built using MSYS2/GCC rather than Visual Studio.

## Dependencies
Install the MSYS2 UCRT64 FreeGLUT package and ensure the UCRT64 compiler is available:
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
```

## Build and run

Open the **MSYS2 UCRT64** terminal. Run each program from its own folder.

### Problem 1
```bash
cd "/c/path/to/Articulus_Cpp_Assignment/Problem1_CircleRasterization"
g++ -std=c++11 main.cpp Canvas.cpp MyCanvas.cpp -o Problem1.exe -lfreeglut -lopengl32 -lglu32 -lwinmm
./Problem1.exe
```

Controls: drag with the left mouse button to define a circle. Press `R` to reset (if supported by this version); press `ESC` to exit.

### Problem 2
```bash
cd "/c/path/to/Articulus_Cpp_Assignment/Problem2_BestFitCircle"
g++ -std=c++11 main.cpp Canvas.cpp MyCanvas.cpp CircleFitter.cpp -o Problem2.exe -lfreeglut -lopengl32 -lglu32 -lwinmm
./Problem2.exe
```

Controls:
- Left-click a grid point to select/deselect it.
- `G`: calculate and draw the best-fit circle.
- `C`: clear selections and remove the fitted circle.
- `ESC`: exit.

## Source layout
- `Problem1_CircleRasterization/`: independent Problem 1 application and source files.
- `Problem2_BestFitCircle/`: independent Problem 2 application, including the separate `CircleFitter` module.
- `Documentation/`: algorithm notes, testing report and screenshots.
- `Extra_Credit/`: reserved for optional ellipse work; no ellipse implementation is claimed.

## Known limitations / notes
- The two programs are separate executables and may contain their own copies of the Canvas framework.
- The project currently uses MSYS2/GCC build commands. Visual Studio `.sln` and `.vcxproj` files are not included because the working environment used GCC, not Visual Studio.
- No separate `GridModel` or `GeometryUtils` module is included; grid and coordinate helpers remain in the application implementation.
- The optional best-fit ellipse task has not been implemented.
- The Problem 2 screenshot in `Documentation/Screenshots/` is a user-provided run screenshot. Capture and add the Problem 1 initial-grid and circle-rasterization screenshots before final submission.
