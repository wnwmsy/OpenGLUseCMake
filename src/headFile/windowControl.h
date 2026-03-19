#pragma once
#include <iostream>
#include <utility>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#ifndef GLM_ENABLE_EXPERIMENTAL
#define GLM_ENABLE_EXPERIMENTAL
#endif
#include <glm/gtx/quaternion.hpp>

using std::pair;

class WindowControl {
public:
    WindowControl();
    ~WindowControl();
    static void processInput(GLFWwindow* window);
    pair<double, double> getMousePosition(GLFWwindow* window) const;
    void getCamera2DMove(GLFWwindow* window, glm::vec3& position, glm::vec3 up, glm::vec3 right);
    void getCamera3DMove(GLFWwindow* window, glm::vec3& position, const glm::vec3& front, glm::vec3 right);
    void Camera3DMouseMove(GLFWwindow* window, glm::vec3& front, glm::vec3 up, glm::vec3 right);
    void setCameraSpeed(float speed);
    void setCameraSensitivity(float sensitivity);
    void setBlinn(GLFWwindow* window, bool& blinn);

private:
    float CameraSpeed = 0.001f;
    bool firstMouse = true;
    float LastX, LastY;
    float cameraSensitivity = 0.1f;
    bool firstSetInputMode = true;
};