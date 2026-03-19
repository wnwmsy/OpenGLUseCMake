#include <vector>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#ifndef VERTEX
#define VERTEX
struct alignas(16) Vertex {
    glm::vec3 position;
    glm::vec2 texCoord;
    glm::vec3 Normal;
};
#endif

class Spherical {
public:
    Spherical(float radius, int sectorCount, int stackCount);
    ~Spherical() = default;
    std::vector<Vertex> getVertices();
    std::vector<unsigned int> getIndices();
    void setRadius(float newRadius);
    void sphereMove(glm::vec3 moveVector);
    glm::mat4 getModel() { return model; }

private:
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    const float PI = 3.14159;
    float radius;
    glm::mat4 model = glm::mat4(1.0f);
};