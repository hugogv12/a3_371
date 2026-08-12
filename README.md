# COMP 371 - Assignment 3 OpenGL Project

This project is set up to follow the same self-contained dependency approach as:

    https://github.com/hugogv12/assignment2_371

The linked Assignment 2 project commits GLFW, GLEW and GLM under `libs/` and
uses relative Visual Studio paths. This Assignment 3 project uses the same idea.

## Project layout

    COMP371_Assignment3_OpenGL/
      COMP371_Assignment3.sln
      COMP371_Assignment3.vcxproj

      src/
        main.cpp
        OBJLoader.cpp

      include/
        OBJLoader.h
        InputBindings.h

      assets/
        chair.obj

      libs/
        glew/
          bin/x64/glew32.dll
          include/GL/...
          lib/x64/glew32.lib

        glfw/
          include/GLFW/...
          lib/x64/glfw3.dll
          lib/x64/glfw3dll.lib

        glm/
          glm/...

      tools/
        setup_libs.ps1
        verify_libs.ps1

      docs/
        TA_Study_Guide.md
        Submission_Checklist.md
        Blender_Export_Notes.md

## First-time setup

You do NOT need vcpkg.

The Visual Studio project automatically checks `libs/` before compiling. If the
libraries are absent, it runs:

    tools\setup_libs.ps1

That script downloads the public Assignment 2 repository supplied by the user
and copies only its third-party `libs/` folder into this project.

You can also run it manually:

    powershell -ExecutionPolicy Bypass -File tools\setup_libs.ps1

After it finishes, `libs/` contains the same dependency bundle used by
Assignment 2:

- GLFW 3.4
- GLEW 2.2.0
- GLM 1.0.1

The corresponding open-source license files are copied with the libraries.

## Visual Studio

1. Open `COMP371_Assignment3.sln`.
2. Select `Debug | x64`.
3. Build the solution.
4. Press F5 or Start Without Debugging.

The project uses relative paths such as:

    $(SolutionDir)libs\glew\include
    $(SolutionDir)libs\glfw\include
    $(SolutionDir)libs\glm

and links:

    glew32.lib
    glfw3dll.lib
    opengl32.lib

After a successful build, Visual Studio copies:

    glew32.dll
    glfw3.dll
    assets/

beside the executable under:

    build\x64\<Configuration>\

This means the built `.exe` can also be run directly.

## Keyboard controls

The main controls now match the Assignment 2 repository supplied by the user.

| Action | Key |
|---|---|
| Translate up/down | W / S |
| Translate left/right | A / D |
| Rotate around Z | Q / E |
| Scale bigger/smaller | R / F |
| Reset transformations | Space |
| Exit | Escape |

Assignment 3 adds these extra 3D controls without replacing the Assignment 2
bindings:

| Extra action | Key |
|---|---|
| Translate in Z | PageUp / PageDown |
| Rotate around X | Up / Down arrows |
| Rotate around Y | Right / Left arrows |

## OBJ model

`assets/chair.obj` is still a generated test placeholder.

Before submission, replace it with the OBJ exported from YOUR Blender chair.

The loader supports:

    v
    v/vt
    v//vn
    v/vt/vn

It triangulates polygonal faces, supports positive and negative OBJ indices,
validates indices, recenters the mesh, and computes an initial fit scale.

## Rotation in place

The loader recenters the chair around local `(0, 0, 0)`.

The model matrix is:

    M = T * Rz * Ry * Rx * S

With GLM column vectors, vertices experience the transforms from right to left:

    Scale
    -> rotate X
    -> rotate Y
    -> rotate Z
    -> translate

The chair therefore rotates around its own recentered origin and remains at its
translated screen/world position instead of orbiting around the world origin.

## Before submission

Run:

    powershell -ExecutionPolicy Bypass -File tools\verify_libs.ps1

Then make sure:

- your real Blender `chair.obj` replaced the placeholder
- Debug x64 builds on a clean Visual Studio session
- the real chair appears as wireframe
- W/S/A/D translate it
- Q/E rotates it
- R/F scales it
- Space resets it
- rotation stays in place after translating the chair
- the whole project ZIP includes the populated `libs/` directory

See the files under `docs/` for demo and submission preparation.
