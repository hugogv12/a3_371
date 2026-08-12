#include "OBJLoader.h"

#include <algorithm>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace
{
    bool parseVertexIndex(const std::string& token,
                          std::size_t sourceVertexCount,
                          std::size_t& outIndex,
                          std::string& outError)
    {
        if (token.empty())
        {
            outError = "Empty OBJ face token.";
            return false;
        }

        const std::size_t slash = token.find('/');
        const std::string indexText =
            (slash == std::string::npos) ? token : token.substr(0, slash);

        if (indexText.empty())
        {
            outError = "OBJ face token has no vertex index: " + token;
            return false;
        }

        int objIndex = 0;
        try
        {
            objIndex = std::stoi(indexText);
        }
        catch (const std::exception&)
        {
            outError = "Invalid OBJ vertex index: " + indexText;
            return false;
        }

        if (objIndex == 0)
        {
            outError = "OBJ indices are 1-based; index 0 is invalid.";
            return false;
        }

        long long resolved = 0;

        if (objIndex > 0)
        {
            // OBJ positive indices are 1-based.
            resolved = static_cast<long long>(objIndex) - 1;
        }
        else
        {
            // Negative indices are relative to the current end of the vertex list.
            // -1 means the most recently defined vertex.
            resolved = static_cast<long long>(sourceVertexCount) + objIndex;
        }

        if (resolved < 0 ||
            resolved >= static_cast<long long>(sourceVertexCount))
        {
            std::ostringstream message;
            message << "OBJ vertex index " << objIndex
                    << " is out of range for " << sourceVertexCount
                    << " defined vertices.";
            outError = message.str();
            return false;
        }

        outIndex = static_cast<std::size_t>(resolved);
        return true;
    }
}

bool OBJLoader::load(const std::string& path,
                     MeshData& outMesh,
                     std::string& outError)
{
    outMesh = MeshData{};
    outError.clear();

    std::ifstream file(path);
    if (!file.is_open())
    {
        outError = "Could not open OBJ file: " + path;
        return false;
    }

    std::vector<glm::vec3> sourceVertices;
    std::string line;
    std::size_t lineNumber = 0;

    while (std::getline(file, line))
    {
        ++lineNumber;

        // Ignore empty lines and full-line comments.
        if (line.empty() || line[0] == '#')
            continue;

        std::istringstream stream(line);
        std::string prefix;
        stream >> prefix;

        if (prefix == "v")
        {
            glm::vec3 vertex(0.0f);

            if (!(stream >> vertex.x >> vertex.y >> vertex.z))
            {
                std::ostringstream message;
                message << "Invalid vertex on OBJ line " << lineNumber << ".";
                outError = message.str();
                return false;
            }

            sourceVertices.push_back(vertex);
        }
        else if (prefix == "f")
        {
            std::vector<std::size_t> faceIndices;
            std::string token;

            while (stream >> token)
            {
                if (!token.empty() && token[0] == '#')
                    break;

                std::size_t vertexIndex = 0;
                std::string parseError;

                if (!parseVertexIndex(token,
                                      sourceVertices.size(),
                                      vertexIndex,
                                      parseError))
                {
                    std::ostringstream message;
                    message << parseError
                            << " OBJ line " << lineNumber << ".";
                    outError = message.str();
                    return false;
                }

                faceIndices.push_back(vertexIndex);
            }

            if (faceIndices.size() < 3)
            {
                std::ostringstream message;
                message << "Face on OBJ line " << lineNumber
                        << " has fewer than 3 vertices.";
                outError = message.str();
                return false;
            }

            // Triangle fan:
            // (0,1,2), (0,2,3), (0,3,4), ...
            for (std::size_t i = 1; i + 1 < faceIndices.size(); ++i)
            {
                outMesh.positions.push_back(sourceVertices[faceIndices[0]]);
                outMesh.positions.push_back(sourceVertices[faceIndices[i]]);
                outMesh.positions.push_back(sourceVertices[faceIndices[i + 1]]);
                ++outMesh.triangleCount;
            }
        }
        // Other OBJ records such as vt, vn, o, g, usemtl, mtllib, s
        // are intentionally ignored for this wireframe assignment.
    }

    if (sourceVertices.empty())
    {
        outError = "OBJ file contains no vertex (v) records.";
        return false;
    }

    if (outMesh.positions.empty())
    {
        outError = "OBJ file contains no renderable faces.";
        return false;
    }

    glm::vec3 minCorner(std::numeric_limits<float>::max());
    glm::vec3 maxCorner(std::numeric_limits<float>::lowest());

    for (const glm::vec3& p : outMesh.positions)
    {
        minCorner = glm::min(minCorner, p);
        maxCorner = glm::max(maxCorner, p);
    }

    outMesh.originalCenter = (minCorner + maxCorner) * 0.5f;

    // Recenter the model. This is the key part that allows rotations to occur
    // around the chair instead of around an unrelated world-space origin.
    for (glm::vec3& p : outMesh.positions)
        p -= outMesh.originalCenter;

    const glm::vec3 dimensions = maxCorner - minCorner;
    const float largestDimension =
        std::max(dimensions.x, std::max(dimensions.y, dimensions.z));

    if (largestDimension > 0.000001f)
        outMesh.fitScale = 2.0f / largestDimension;
    else
        outMesh.fitScale = 1.0f;

    return true;
}
