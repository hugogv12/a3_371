# Vendored third-party libraries

This project follows the same `libs/` layout as:

    https://github.com/hugogv12/assignment2_371

Expected contents after setup:

    libs/
      glew/
        bin/x64/glew32.dll
        include/GL/glew.h
        lib/x64/glew32.lib
        LICENSE.txt

      glfw/
        include/GLFW/glfw3.h
        include/GLFW/glfw3native.h
        lib/x64/glfw3.dll
        lib/x64/glfw3dll.lib
        LICENSE.md

      glm/
        glm/
          glm.hpp
          ...
          copying.txt

The linked Assignment 2 repository uses:

- GLEW 2.2.0
- GLFW 3.4
- GLM 1.0.1

Run:

    tools\setup_libs.ps1

or simply build the Visual Studio solution. The project invokes the setup
script automatically before compilation when these files are missing.

The setup script copies only the third-party `libs/` folder from the public
Assignment 2 repository and preserves the libraries' license files.
