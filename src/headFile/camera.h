#pragma once
#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include"windowControl.h"

#ifndef CAMERATYPE
#define CAMERATYPE
#define CAMERA3D 1
#endif

using glm::vec3;
using glm::vec4;
using glm::mat3;
using glm::mat4;

class Camera {
public:
    Camera(int cameraType = CAMERA3D, vec3 target = vec3(0.0f, 0.0f, 0.0f), vec3 position = vec3(0.0f, 0.0f, 3.0f));
    ~Camera();  
    mat4 getView();
    mat4 getProjection();
    vec3& getPosition();
    vec3& getFront();
    vec3 getUp();
    vec3 getRight();
    void updateCamera3D();
    void updateCameraSize();
private:
    int cameraType;
    vec3 target;
    vec3 position;
    vec3 front;
    vec3 worldUp;
    vec3 up;
    vec3 right;
    mat4 view = mat4(1.0f);
    mat4 projection = mat4(1.0f);
    int width, height;
    float aspect;
    float localHeight = 600.0f;
    float localWidth;
    float viewport3DSize = 45.0f;
};