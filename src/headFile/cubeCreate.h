#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using std::vector;

#ifndef VERTEX
#define VERTEX
struct alignas(16) Vertex {
    glm::vec3 position;
    glm::vec2 texCoord;
    glm::vec3 Normal;
};
#endif

class CubeCreate {
public:
    CubeCreate();
    ~CubeCreate();
    vector<Vertex> getVertices();
    vector<unsigned int> getIndices();
    vector<glm::vec3> getNormalVector() { return normalVector; }
    glm::mat4 getModel() { return model; }
    void cubeMove(glm::vec3 moveVector);
private:
    vector<glm::vec3> normalVector = {
        glm::vec3(0.0f, 0.0f, 1.0f),   // 前面
        glm::vec3(1.0f, 0.0f, 0.0f),   // 右面
        glm::vec3(0.0f, 0.0f, -1.0f),  // 后面
        glm::vec3(-1.0f, 0.0f, 0.0f),  // 左面
        glm::vec3(0.0f, 1.0f, 0.0f),   // 上面
        glm::vec3(0.0f, -1.0f, 0.0f)   // 下面
    };
    vector<Vertex> vertices;
    vector<unsigned int> indices;
    glm::mat4 model = glm::mat4(1.0f);
};