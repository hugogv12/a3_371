# TA Demo Study Guide

These answers describe THIS project.

## What does GLFW do?

GLFW creates the window and OpenGL context and handles keyboard/window input.

## What does GLEW do?

GLEW loads the OpenGL function pointers needed for modern OpenGL calls.

## Why is GLEW initialized after the OpenGL context?

GLEW needs a valid current OpenGL context before it can load the function pointers.

## What is the VAO?

The VAO stores the vertex attribute configuration. In this project, attribute location 0 is the vertex position.

## What is the VBO?

The VBO stores the expanded triangle vertex positions in GPU memory.

## Why is there no EBO?

The OBJ loader expands the OBJ indices into a flat triangle list. Therefore the project can use `glDrawArrays(GL_TRIANGLES, ...)` instead of indexed `glDrawElements`.

## Why are normals and textures not used?

The OpenGL portion of the assignment only requires a wireframe. The fragment shader therefore uses one constant color, so normals and textures are unnecessary.

## How are OBJ quads handled?

A face with vertices `0,1,2,3` is triangulated as:

- `0,1,2`
- `0,2,3`

This is triangle-fan triangulation.

## What OBJ face styles are accepted?

The parser reads the vertex index from:

- `v`
- `v/vt`
- `v//vn`
- `v/vt/vn`

Texture-coordinate and normal indices are ignored.

## Why does the chair rotate in place?

The loader recenters the model around its bounding-box center. The model matrix is then:

    M = T * Rz * Ry * Rx * S

The rotation happens around the recentered local origin before translation is applied to the final vertex position.

## What is the Model matrix?

It transforms the chair from local/model coordinates into world coordinates.

## What is the View matrix?

It represents the camera.

## What is the Projection matrix?

It creates the perspective projection and maps camera-space positions toward clip space.

## Why does the shader calculate P * V * M * position?

The position begins in local space. Model transforms it into world space, View into camera space, and Projection into clip space.

## Why use delta time?

Keyboard movement and rotation are multiplied by elapsed time between frames so the speed is based on seconds instead of frame count.

## Why is delta time clamped?

If the debugger pauses, the window is dragged, or the system stalls, one frame could have a huge delta time. Clamping prevents a sudden giant transformation jump.

## What does glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) do?

The geometry is still submitted as triangles, but OpenGL rasterizes only the polygon edges. That creates the required wireframe.

## Why does the loader compute fitScale?

Blender exports may have very different numeric sizes. The loader computes a uniform scale based on the model's largest bounding-box dimension so the object starts at a useful visible size. Keyboard scaling is applied on top of that.

## Where do I change the assignment keyboard controls?

`include/InputBindings.h`.

The assignment requires the same keys used in Assignment 2, so those constants must match your own Assignment 2.


## Which keys came from Assignment 2?

The supplied Assignment 2 repository uses:

- `W/S` for vertical translation
- `A/D` for horizontal translation
- `Q/E` for Z rotation
- `R/F` for scaling
- `Space` to reset
- `Escape` to quit

This Assignment 3 project preserves those mappings. Extra 3D axes use separate
additional keys.

## Where are GLFW, GLEW and GLM?

They are stored under `libs/`, using the same relative-path layout as the
supplied Assignment 2 project.

The Visual Studio project includes the GLEW/GLFW/GLM header directories,
links the x64 GLEW and GLFW import libraries, and copies the two DLLs next to
the built executable.
