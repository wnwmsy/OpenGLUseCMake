#include "windowControl.h"
#ifndef GLM_ENABLE_EXPERIMENTAL
#define GLM_ENABLE_EXPERIMENTAL
#endif

WindowControl::WindowControl(){

}
WindowControl::~WindowControl() {
}
void WindowControl::processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}
pair<double, double> WindowControl::getMousePosition(GLFWwindow* window) const {
    double xpos, ypos;
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwGetCursorPos(window, &xpos, &ypos);
    return {xpos, ypos};
}

void WindowControl::getCamera2DMove(GLFWwindow* window, glm::vec3& position, glm::vec3 up, glm::vec3 right) {
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        position += up * CameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        position -= up * CameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        position -= right * CameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        position += right * CameraSpeed;
}

void WindowControl::getCamera3DMove(GLFWwindow* window, glm::vec3& position, const glm::vec3& front, glm::vec3 right) {
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        position += front * CameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        position -= front * CameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        position -= right * CameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        position += right * CameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        position += glm::vec3(0.0f, 1.0f, 0.0f) * CameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        position -= glm::vec3(0.0f, 1.0f, 0.0f) * CameraSpeed;
}

void WindowControl::Camera3DMouseMove(GLFWwindow* window, glm::vec3& front, glm::vec3 up, glm::vec3 right) {
    if (firstSetInputMode) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        firstSetInputMode = false;
    }
    
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    int tempX, tempY;
    if(firstMouse) {
        glfwGetFramebufferSize(window, &tempX, &tempY);
        LastX = static_cast<float>(tempX);
        LastY = static_cast<float>(tempY);
        LastX /= 2;
        LastY /= 2;
        firstMouse = false;
    }
    float xoffset = static_cast<float>(LastX - xpos);
    float yoffset = static_cast<float>(LastY - ypos);
    LastX = static_cast<float>(xpos);
    LastY = static_cast<float>(ypos);

    if ((glm::dot(front, glm::vec3(0.0f, 1.0f, 0.0f)) > 0.95f && yoffset >= 0) || (glm::dot(front, glm::vec3(0.0f, -1.0f, 0.0f)) > 0.95f && yoffset <= 0)) {
        yoffset = 0;
    }
    xoffset *= cameraSensitivity;
    yoffset *= cameraSensitivity;

    glm::quat quantation;
    quantation = glm::angleAxis(glm::radians(xoffset), up) * glm::angleAxis(glm::radians(yoffset), right);

    glm::mat4 rotation = glm::toMat4(quantation);
    front = glm::normalize(glm::vec3(rotation * glm::vec4(front, 0.0f)));
}

void WindowControl::setCameraSpeed(float speed) {
    CameraSpeed = speed;
}

void WindowControl::setCameraSensitivity(float sensitivity) {
    cameraSensitivity = sensitivity;
}

void WindowControl::setBlinn(GLFWwindow* window, bool& blinn) {
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
        blinn = !blinn;
    }
}