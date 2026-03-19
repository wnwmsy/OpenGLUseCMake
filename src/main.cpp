#pragma once
#include <filesystem>
#include <iostream>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "cubeCreate.h"
#include "camera.h"
#include "shader.h"
#include "spherical.h"
#include "vertexSetting.h"
#include "windowControl.h"
#include "myTexture.h"


using std::cout;
using std::endl;

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {
    cout << "Current path:" << std::filesystem::current_path() << endl;

    if (!glfwInit())    return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "TD Game", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << endl;
        return -1;
    }

    Shader shaderTest("assets/shaders/vertex/vertexSource.vert", "assets/shaders/fragment/fragmentColorTest.frag");
    Shader shaderLight("assets/shaders/vertex/vertexSource.vert", "assets/shaders/fragment/fragmentSource.frag");
    WindowControl windowControl;
    
    myTexture textureText("assets/textures/sun.jpg");
    
    // 建立3D正方体
    CubeCreate cube;
    std::vector<Vertex> cubeVertices = cube.getVertices();
    std::vector<unsigned int> cubeIndices = cube.getIndices();

    VertexSetting cubeVertexSetting(cubeVertices, cubeIndices, false, true);

    // 建立光源正方体
    // CubeCreate lightCube;


    // 建立光源球体
    Spherical lightCube(0.5f, 36, 18);
    glm::vec3 lightPosition = glm::vec3(5.0f, 5.0f, 0.0f);
    lightCube.sphereMove(lightPosition);
    std::vector<Vertex> lightVertices = lightCube.getVertices();
    std::vector<unsigned int> lightIndices = lightCube.getIndices();
    VertexSetting lightVertexSetting(lightVertices, lightIndices, true);

    // 设置摄像机
    glm::vec3 target = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f);
    Camera camera(CAMERA3D, target, position);
    glm::mat4 cubeModel;
    glm::mat4 view;
    glm::mat4 projection;
    glm::mat4 lightModel;
    bool blinn = false;

    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(window)) {

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        camera.updateCamera3D();
        camera.updateCameraSize();
        
        windowControl.processInput(window);
        shaderTest.use();
        

        glBindVertexArray(cubeVertexSetting.getVAO());
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(cubeIndices.size()), GL_UNSIGNED_INT, 0);
        

        windowControl.setBlinn(window, blinn);
        windowControl.getCamera3DMove(window, camera.getPosition(), camera.getFront(), camera.getRight());
        windowControl.Camera3DMouseMove(window, camera.getFront(), camera.getUp(), camera.getRight());
        cubeModel = cube.getModel();
        view = camera.getView();
        projection = camera.getProjection();
        shaderTest.setMat4("model", glm::value_ptr(cubeModel));
        shaderTest.setMat4("view", glm::value_ptr(view));
        shaderTest.setMat4("projection", glm::value_ptr(projection));

        lightPosition.x = 5.0f * cos(static_cast<float>(glfwGetTime()) / 5.0f);
        lightPosition.y = 5.0f * sin(static_cast<float>(glfwGetTime()) / 5.0f);
        lightCube.sphereMove(lightPosition);

        shaderTest.setVec3("light.LightColor", glm::value_ptr(glm::vec3(1.0f, 0.5f, 0.31f)));
        shaderTest.setVec3("light.LightPos", glm::value_ptr(lightPosition));
        shaderTest.setFloat("light.Shininess", 128.0f);
        shaderTest.setBool("blinn", blinn);
        shaderTest.setVec3("cubesurface.ObjectColor", glm::value_ptr(glm::vec3(1.0f, 0.5f, 0.31f)));
        shaderTest.setVec3("lightStrength.AmbientStrength", glm::value_ptr(glm::vec3(0.2f, 0.2f, 0.2f)));
        shaderTest.setVec3("lightStrength.DiffuseStrength", glm::value_ptr(glm::vec3(0.5f, 0.5f, 0.5f)));
        shaderTest.setVec3("lightStrength.SpecularStrength", glm::value_ptr(glm::vec3(1.0f, 1.0f, 1.0f)));
        position = camera.getPosition();
        shaderTest.setVec3("viewPos", glm::value_ptr(position));
        shaderTest.setFloat("attenuation.constant", 1.0f);
        shaderTest.setFloat("attenuation.linear", 0.027f);
        shaderTest.setFloat("attenuation.quadratic", 0.028f);

        shaderLight.use();
        textureText.bindTexture(0);
        glBindVertexArray(lightVertexSetting.getVAO());
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(lightIndices.size()), GL_UNSIGNED_INT, 0);
        lightModel = lightCube.getModel();
        shaderLight.setMat4("model", glm::value_ptr(lightModel));
        shaderLight.setMat4("view", glm::value_ptr(view));
        shaderLight.setMat4("projection", glm::value_ptr(projection));

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}