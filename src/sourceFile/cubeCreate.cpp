#include "cubeCreate.h"

CubeCreate::CubeCreate() {
    glm::vec3 u, v;
    for(auto face = 0; face < 6; ++face) {
        if ((abs(normalVector[face].x)) > 0.9f) {
            u = glm::vec3(0.0f, 1.0f, 0.0f);
            v = glm::vec3(0.0f, 0.0f, 1.0f);
        }else if ((abs(normalVector[face].y)) > 0.9f) {
            u = glm::vec3(1.0f, 0.0f, 0.0f);
            v = glm::vec3(0.0f, 0.0f, 1.0f);
        }else {
            u = glm::vec3(1.0f, 0.0f, 0.0f);
            v = glm::vec3(0.0f, 1.0f, 0.0f);
        }
        unsigned int startIndex = static_cast<unsigned int>(vertices.size());
        std::vector<glm::vec2> texCoords = {
            glm::vec2(0.0f, 0.0f),
            glm::vec2(1.0f, 0.0f),
            glm::vec2(0.0f, 1.0f),
            glm::vec2(1.0f, 1.0f)
        };
        for(auto corner = 0; corner < 4; ++corner) {
            Vertex vertex;
            glm::vec2 tc = texCoords[corner] - glm::vec2(0.5f, 0.5f);
            vertex.position = normalVector[face] * 0.5f + (u * tc.x + v * tc.y) * 1.0f;
            vertex.texCoord = texCoords[corner];
            vertex.Normal = normalVector[face];
            vertices.push_back(vertex);
        }
        indices.push_back(startIndex);
        indices.push_back(startIndex + 1);
        indices.push_back(startIndex + 2);
        indices.push_back(startIndex + 1);
        indices.push_back(startIndex + 3);
        indices.push_back(startIndex + 2);
    }
}
CubeCreate::~CubeCreate() {

}
vector<Vertex> CubeCreate::getVertices() {
    return vertices;
}
vector<unsigned int> CubeCreate::getIndices() {
    return indices;
}

void CubeCreate::cubeMove(glm::vec3 moveVector) {
    model = glm::translate(glm::mat4(1.0), moveVector);
}