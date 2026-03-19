#pragma once
#include <cstddef>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>

#ifndef VERTEX
#define VERTEX
struct alignas(16) Vertex {
    glm::vec3 position;
    glm::vec2 texCoord;
    glm::vec3 Normal;
};
#endif

class VertexSetting {
public:
    // 使用VAO和VBO进行顶点设置
    VertexSetting(std::vector<Vertex>& vertices, bool useTexture = false, bool useNormal = false);
    // 使用VAO、VBO和EBO进行顶点设置
    VertexSetting(std::vector<Vertex>& vertices, std::vector<unsigned int>& indices, bool useTexture = false, bool useNormal = false);
    ~VertexSetting();
    unsigned int getVAO() const { return VAO; }
private:
    unsigned int VAO, VBO, EBO;
};