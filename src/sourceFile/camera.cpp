#include "camera.h"

Camera::Camera(int cameraType, vec3 target, vec3 position) {
    this->cameraType = cameraType;
    this->target = target;
    this->position = position;
    front = glm::normalize(this->target - this->position);
    vec3 y = vec3(front.x, front.y + 1.0f, front.z);
    worldUp = vec3(0.0f, 1.0f, 0.0f);
    right = glm::normalize(glm::cross(front, y));
    up = glm::normalize(glm::cross(right, front));
    view = glm::lookAt(this->position, this->position + front, up);

    glfwGetFramebufferSize(glfwGetCurrentContext(), &width, &height);
    aspect = static_cast<float>(width) / static_cast<float>(height);

    try {
        if (cameraType == CAMERA3D) {
            projection = glm::perspective(glm::radians(viewport3DSize), aspect, 0.1f, 100.0f);
        }else {
            throw std::invalid_argument("Invalid camera type");
        }
    }catch (const std::exception& e) {
        std::cerr << "Error initializing camera: " << e.what() << std::endl;
    }
}

Camera::~Camera() {
}

mat4 Camera::getView() {
    return view;
}

mat4 Camera::getProjection() {
    return projection;
}

vec3& Camera::getPosition() {
    return position;
}

vec3& Camera::getFront() {
    return front;
}

vec3 Camera::getUp() {
    return up;
}

vec3 Camera::getRight() {
    return right;
}

void Camera::updateCamera3D() {     // 与windowControl类的getCameraMove和CameraMouseMove函数合用
    if (cameraType != CAMERA3D) {
        std::cerr << "Error: Attempting to update 3D camera with incorrect camera type" << std::endl;
        return;
    }
    vec3 y = vec3(front.x, front.y + 1.0f, front.z);
    right = glm::normalize(glm::cross(front, y));
    up = glm::normalize(glm::cross(right, front));
    view = glm::lookAt(position, position + front, worldUp);
}

void Camera::updateCameraSize() {
    glfwGetFramebufferSize(glfwGetCurrentContext(), &width, &height);
    aspect = static_cast<float>(width) / static_cast<float>(height);
    if (cameraType == CAMERA3D) {
        projection = glm::perspective(glm::radians(viewport3DSize), aspect, 0.1f, 100.0f);
    }
}