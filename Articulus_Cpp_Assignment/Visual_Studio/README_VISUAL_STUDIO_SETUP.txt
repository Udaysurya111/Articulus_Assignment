# Visual Studio project files

Two Visual Studio solution/project pairs are provided:
- `Problem1_CircleRasterization/Problem1_CircleRasterization.sln`
- `Problem2_BestFitCircle/Problem2_BestFitCircle.sln`

## Important dependency note
Your current working setup uses MSYS2 UCRT64 + GCC. Visual Studio uses Microsoft's MSVC compiler. The MSYS2 library `libfreeglut.a` is a MinGW/GCC library and is not the correct library to link from an MSVC project.

Install an **MSVC-compatible x64 FreeGLUT development package** (headers and `.lib` files), or use a FreeGLUT package built for your exact Visual Studio toolset. Do not point Visual Studio at `C:\msys64\ucrt64\lib\libfreeglut.a`.

## Configure the FreeGLUT path
1. Install/extract the MSVC-compatible FreeGLUT x64 package.
2. In Visual Studio, open the relevant `.sln`.
3. Right-click the project → Properties.
4. Select `All Configurations` and `x64`.
5. Under **C/C++ → General → Additional Include Directories**, add the folder containing `GL\freeglut.h` (for example `C:\Libraries\freeglut\include`).
6. Under **Linker → General → Additional Library Directories**, add the x64 folder containing `freeglut.lib`.
7. Under **Linker → Input → Additional Dependencies**, ensure these are present:
   `freeglut.lib;opengl32.lib;glu32.lib;winmm.lib`
8. Copy the matching `freeglut.dll` beside the built `.exe` (if your FreeGLUT package uses a DLL).
9. Build using `x64` and `Debug` or `Release`.

The project files use the `FREEGLUT_ROOT` MSBuild property. You can set it in **View → Other Windows → Property Manager** via a user property sheet, or replace the `$(FREEGLUT_ROOT)` paths in the `.vcxproj` with your actual include and library paths.

## Existing MSYS2 workflow
You do not need Visual Studio to build the working GCC programs. The root `README.md` contains the MSYS2 UCRT64 commands. Keep the GCC and MSVC builds separate.
