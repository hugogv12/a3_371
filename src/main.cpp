#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>

#include "InputBindings.h"
#include "OBJLoader.h"

#ifndef PROJECT_ASSET_DIR
#define PROJECT_ASSET_DIR "assets"
#endif

namespace
{
    constexpr int WINDOW_WIDTH  = 1024;
    constexpr int WINDOW_HEIGHT = 768;

    constexpr float TRANSLATE_SPEED = 1.5f;  // world units per second
    constexpr float ROTATE_SPEED    = 60.0f; // degrees per second
    constexpr float SCALE_SPEED     = 0.8f;  // scale units per second
    constexpr float MIN_SCALE       = 0.05f;
    constexpr float MAX_FRAME_DT    = 0.10f; // avoids giant jumps after pauses

    struct TransformState
    {
        glm::vec3 translation{0.0f};
        glm::vec3 rotationDegrees{0.0f};
        float scaleFactor = 1.0f;
    };

    const char* VERTEX_SHADER_SOURCE = R"(
        #version 330 core

        layout(location = 0) in vec3 aPos;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        void main()
        {
            gl_Position = projection * view * model * vec4(aPos, 1.0);
        }
    )";

    const char* FRAGMENT_SHADER_SOURCE = R"(
        #version 330 core

        out vec4 FragColor;

        void main()
        {
            // Assignment 3 only requires wireframe output, so a constant
            // light-brown chair color is enough.
            FragColor = vec4(0.82, 0.64, 0.42, 1.0);
        }
    )";

    void glfwErrorCallback(int errorCode, const char* description)
    {
        std::cerr << "GLFW error " << errorCode << ": "
                  << (description ? description : "Unknown error")
                  << '\n';
    }

    void framebufferSizeCallback(GLFWwindow*, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    GLuint compileShader(GLenum type, const char* source)
    {
        const GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (success != GL_TRUE)
        {
            GLint logLength = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

            std::string log(static_cast<std::size_t>(std::max(logLength, 1)), '\0');
            glGetShaderInfoLog(shader,
                               static_cast<GLsizei>(log.size()),
                               nullptr,
                               log.data());

            std::cerr << "Shader compilation failed:\n" << log << '\n';
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    GLuint createShaderProgram()
    {
        const GLuint vertexShader =
            compileShader(GL_VERTEX_SHADER, VERTEX_SHADER_SOURCE);
        if (vertexShader == 0)
            return 0;

        const GLuint fragmentShader =
            compileShader(GL_FRAGMENT_SHADER, FRAGMENT_SHADER_SOURCE);
        if (fragmentShader == 0)
        {
            glDeleteShader(vertexShader);
            return 0;
        }

        const GLuint program = glCreateProgram();
        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);
        glLinkProgram(program);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);

        if (success != GL_TRUE)
        {
            GLint logLength = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);

            std::string log(static_cast<std::size_t>(std::max(logLength, 1)), '\0');
            glGetProgramInfoLog(program,
                                static_cast<GLsizei>(log.size()),
                                nullptr,
                                log.data());

            std::cerr << "Shader program link failed:\n" << log << '\n';
            glDeleteProgram(program);
            return 0;
        }

        return program;
    }

    bool keyPressed(GLFWwindow* window, int key)
    {
        return glfwGetKey(window, key) == GLFW_PRESS;
    }

    void processInput(GLFWwindow* window,
                      float dt,
                      TransformState& transform)
    {
        if (keyPressed(window, InputBindings::Exit))
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        // Translation
        if (keyPressed(window, InputBindings::TranslateLeft))
            transform.translation.x -= TRANSLATE_SPEED * dt;

        if (keyPressed(window, InputBindings::TranslateRight))
            transform.translation.x += TRANSLATE_SPEED * dt;

        if (keyPressed(window, InputBindings::TranslateUp))
            transform.translation.y += TRANSLATE_SPEED * dt;

        if (keyPressed(window, InputBindings::TranslateDown))
            transform.translation.y -= TRANSLATE_SPEED * dt;

        if (keyPressed(window, InputBindings::TranslateForward))
            transform.translation.z += TRANSLATE_SPEED * dt;

        if (keyPressed(window, InputBindings::TranslateBackward))
            transform.translation.z -= TRANSLATE_SPEED * dt;

        // Rotation
        if (keyPressed(window, InputBindings::RotateXPositive))
            transform.rotationDegrees.x += ROTATE_SPEED * dt;

        if (keyPressed(window, InputBindings::RotateXNegative))
            transform.rotationDegrees.x -= ROTATE_SPEED * dt;

        if (keyPressed(window, InputBindings::RotateYPositive))
            transform.rotationDegrees.y += ROTATE_SPEED * dt;

        if (keyPressed(window, InputBindings::RotateYNegative))
            transform.rotationDegrees.y -= ROTATE_SPEED * dt;

        if (keyPressed(window, InputBindings::RotateZPositive))
            transform.rotationDegrees.z += ROTATE_SPEED * dt;

        if (keyPressed(window, InputBindings::RotateZNegative))
            transform.rotationDegrees.z -= ROTATE_SPEED * dt;

        // Scaling
        if (keyPressed(window, InputBindings::ScaleUp))
            transform.scaleFactor += SCALE_SPEED * dt;

        if (keyPressed(window, InputBindings::ScaleDown))
            transform.scaleFactor -= SCALE_SPEED * dt;

        if (transform.scaleFactor < MIN_SCALE)
            transform.scaleFactor = MIN_SCALE;

        // Reset
        if (keyPressed(window, InputBindings::Reset))
            transform = TransformState{};
    }

    glm::mat4 buildModelMatrix(const TransformState& transform,
                               float fitScale)
    {
        glm::mat4 model(1.0f);

        // With GLM column vectors, these calls produce:
        //
        // M = T * Rz * Ry * Rx * S
        //
        // so a vertex experiences:
        // Scale -> X rotation -> Y rotation -> Z rotation -> Translation.
        //
        // Because OBJLoader recenters the chair around local (0,0,0),
        // the rotations occur around the chair itself. Translation happens
        // last from the vertex's point of view, so the chair does not orbit.
        model = glm::translate(model, transform.translation);

        model = glm::rotate(model,
                            glm::radians(transform.rotationDegrees.z),
                            glm::vec3(0.0f, 0.0f, 1.0f));

        model = glm::rotate(model,
                            glm::radians(transform.rotationDegrees.y),
                            glm::vec3(0.0f, 1.0f, 0.0f));

        model = glm::rotate(model,
                            glm::radians(transform.rotationDegrees.x),
                            glm::vec3(1.0f, 0.0f, 0.0f));

        const float totalScale = fitScale * transform.scaleFactor;
        model = glm::scale(model, glm::vec3(totalScale));

        return model;
    }

    std::string defaultObjPath()
    {
        return std::string(PROJECT_ASSET_DIR) + "/chair.obj";
    }

    void printControls()
    {
        std::cout
            << "\nControls\n"
            << "--------\n"
            << "Assignment 2 keys:\n"
            << "  Translation X/Y: A/D and W/S\n"
            << "  Rotation Z:       Q/E\n"
            << "  Scaling:          R/F\n"
            << "  Reset:            Space\n"
            << "  Exit:             Escape\n"
            << "Extra Assignment 3 controls:\n"
            << "  Translation Z:    PageUp/PageDown\n"
            << "  Rotation X:       Up/Down arrows\n"
            << "  Rotation Y:       Right/Left arrows\n\n";
    }
}

int main(int argc, char** argv)
{
    glfwSetErrorCallback(glfwErrorCallback);

    if (glfwInit() != GLFW_TRUE)
    {
        std::cerr << "Failed to initialize GLFW.\n";
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window =
        glfwCreateWindow(WINDOW_WIDTH,
                         WINDOW_HEIGHT,
                         "COMP 371 - Assignment 3 - Chair",
                         nullptr,
                         nullptr);

    if (window == nullptr)
    {
        std::cerr << "Failed to create GLFW window.\n";
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSwapInterval(1);

    glewExperimental = GL_TRUE;
    const GLenum glewResult = glewInit();

    if (glewResult != GLEW_OK)
    {
        std::cerr << "Failed to initialize GLEW: "
                  << reinterpret_cast<const char*>(
                         glewGetErrorString(glewResult))
                  << '\n';

        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    // GLEW can leave GL_INVALID_ENUM behind in a core profile.
    // Clearing it here avoids confusing later debugging.
    while (glGetError() != GL_NO_ERROR)
    {
    }

    int framebufferWidth = 0;
    int framebufferHeight = 0;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    // The assignment explicitly says wireframe is all that is required.
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    const std::string objPath =
        (argc >= 2 && argv[1] != nullptr)
            ? std::string(argv[1])
            : defaultObjPath();

    MeshData mesh;
    std::string loadError;

    if (!OBJLoader::load(objPath, mesh, loadError))
    {
        std::cerr << "OBJ load failed: " << loadError << '\n'
                  << "Expected OBJ path: " << objPath << '\n';

        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    std::cout << "Loaded OBJ: " << objPath << '\n'
              << "Triangles: " << mesh.triangleCount << '\n'
              << "Expanded vertices: " << mesh.positions.size() << '\n'
              << "Original bounding-box center: ("
              << mesh.originalCenter.x << ", "
              << mesh.originalCenter.y << ", "
              << mesh.originalCenter.z << ")\n"
              << "Automatic fit scale: " << mesh.fitScale << '\n';

    printControls();

    GLuint vao = 0;
    GLuint positionVbo = 0;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &positionVbo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, positionVbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(
                     mesh.positions.size() * sizeof(glm::vec3)),
                 mesh.positions.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,                  // layout(location = 0)
        3,                  // x, y, z
        GL_FLOAT,
        GL_FALSE,
        sizeof(glm::vec3),
        reinterpret_cast<void*>(0));

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    const GLuint shaderProgram = createShaderProgram();
    if (shaderProgram == 0)
    {
        glDeleteBuffers(1, &positionVbo);
        glDeleteVertexArrays(1, &vao);
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    const GLint modelLocation =
        glGetUniformLocation(shaderProgram, "model");
    const GLint viewLocation =
        glGetUniformLocation(shaderProgram, "view");
    const GLint projectionLocation =
        glGetUniformLocation(shaderProgram, "projection");

    if (modelLocation < 0 || viewLocation < 0 || projectionLocation < 0)
    {
        std::cerr << "Could not find one or more MVP uniforms.\n";

        glDeleteProgram(shaderProgram);
        glDeleteBuffers(1, &positionVbo);
        glDeleteVertexArrays(1, &vao);
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    const glm::mat4 view =
        glm::lookAt(
            glm::vec3(0.0f, 0.75f, 4.0f), // camera position
            glm::vec3(0.0f, 0.0f, 0.0f),  // target
            glm::vec3(0.0f, 1.0f, 0.0f)); // up direction

    TransformState transform;
    float lastFrameTime = static_cast<float>(glfwGetTime());

    while (glfwWindowShouldClose(window) == GLFW_FALSE)
    {
        const float now = static_cast<float>(glfwGetTime());
        float dt = now - lastFrameTime;
        lastFrameTime = now;

        // A breakpoint, window drag, or system pause can create a huge dt.
        // Clamp it so the chair does not suddenly jump across the scene.
        dt = std::min(dt, MAX_FRAME_DT);

        glfwPollEvents();
        processInput(window, dt, transform);

        glfwGetFramebufferSize(
            window, &framebufferWidth, &framebufferHeight);

        // A minimized window can have a zero framebuffer dimension.
        if (framebufferWidth <= 0 || framebufferHeight <= 0)
            continue;

        const float aspect =
            static_cast<float>(framebufferWidth) /
            static_cast<float>(framebufferHeight);

        const glm::mat4 projection =
            glm::perspective(
                glm::radians(45.0f),
                aspect,
                0.1f,
                100.0f);

        const glm::mat4 model =
            buildModelMatrix(transform, mesh.fitScale);

        glClearColor(0.07f, 0.07f, 0.10f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glUniformMatrix4fv(
            modelLocation,
            1,
            GL_FALSE,
            glm::value_ptr(model));

        glUniformMatrix4fv(
            viewLocation,
            1,
            GL_FALSE,
            glm::value_ptr(view));

        glUniformMatrix4fv(
            projectionLocation,
            1,
            GL_FALSE,
            glm::value_ptr(projection));

        glBindVertexArray(vao);
        glDrawArrays(
            GL_TRIANGLES,
            0,
            static_cast<GLsizei>(mesh.positions.size()));
        glBindVertexArray(0);

        glfwSwapBuffers(window);
    }

    glDeleteProgram(shaderProgram);
    glDeleteBuffers(1, &positionVbo);
    glDeleteVertexArrays(1, &vao);

    glfwDestroyWindow(window);
    glfwTerminate();

    return EXIT_SUCCESS;
}
