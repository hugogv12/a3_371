#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <glm/glm.hpp>

struct MeshData
{
    // Expanded triangle list suitable for glDrawArrays(GL_TRIANGLES, ...).
    std::vector<glm::vec3> positions;

    // Bounding-box center before the loader recenters the mesh.
    glm::vec3 originalCenter{0.0f};

    // Uniform scale that makes the largest model dimension approximately 2 units.
    // This makes Blender exports of different sizes visible with the fixed camera.
    float fitScale = 1.0f;

    std::size_t triangleCount = 0;
};

class OBJLoader
{
public:
    // Loads a Wavefront OBJ file.
    //
    // Supported face token styles:
    //   v
    //   v/vt
    //   v//vn
    //   v/vt/vn
    //
    // Texture coordinates and normals are intentionally ignored because
    // Assignment 3 only requires a wireframe OpenGL display.
    //
    // Faces with more than 3 vertices are triangulated using a fan.
    // Positive and negative OBJ vertex indices are supported.
    //
    // The final expanded vertex list is recentered around its bounding-box center
    // so that rotation occurs around the model itself.
    static bool load(const std::string& path, MeshData& outMesh, std::string& outError);
};
