#include "spherical.h"

Spherical::Spherical(float radius, int sectorCount, int stackCount) {   //radius: 球体半径，sectorCount: 经度数量，stackCount: 纬度数量
    this->radius = radius;
    glm::vec3 position;
    glm::vec2 texCoord;
    glm::vec3 normal;

    float sectorStep = 2 * PI / sectorCount;
    float stackStep = PI / stackCount;
    float sectorAngle, stackAngle;

    for (auto i = 0; i < stackCount; ++i) {
        stackAngle = PI / 2 - i * stackStep;  // 从 pi/2 到 -pi/2
        float xy = radius * cosf(stackAngle);   // r * cos(u)
        float z = radius * sinf(stackAngle);    // r * sin(u)

        for (auto j = 0; j < sectorCount; ++j) {
            sectorAngle = j * sectorStep;       // 从 0 到 2pi

            position.x = xy * cosf(sectorAngle); // r * cos(u) * cos(v)
            position.y = xy * sinf(sectorAngle); // r * cos(u) * sin(v)
            position.z = z;                      // r * sin(u)

            texCoord.x = float(j) / sectorCount;
            texCoord.y = float(i) / stackCount;
            normal = glm::normalize(position);

            vertices.push_back({position, texCoord, normal});
        }
    }

    for (auto i = 0; i < stackCount; ++i) { //求索引
        unsigned int k1 = i * sectorCount;     // 当前纬度的第一个顶点
        unsigned int k2 = k1 + sectorCount;    // 下一个纬度的第一个顶点
        for (auto j = 0; j < sectorCount; ++j, ++k1, ++k2) {
            // 顶部和底部都是所有的顶点在同一点上，可以将它们视为一个顶点，因此可以只使用一个三角形来表示顶部和底部的扇形
            // 下方条件为了避免在顶部和底部生成重复的三角形，以及在中间能够正常生成两个三角形
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != (stackCount - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }

    }

}

std::vector<Vertex> Spherical::getVertices() {
    return vertices;
}

std::vector<unsigned int> Spherical::getIndices() {
    return indices;
}

void Spherical::setRadius(float newRadius) {
    radius = newRadius;
    for (auto& vertex : vertices) {
        vertex.position = glm::normalize(vertex.position) * radius;
        vertex.Normal = glm::normalize(vertex.position);
    }
}

void Spherical::sphereMove(glm::vec3 moveVector) {
    model = glm::translate(glm::mat4(1.0f), moveVector);
}