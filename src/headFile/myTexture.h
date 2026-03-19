#pragma once
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"

class myTexture {
public:
    myTexture(const char* imagePath);
    ~myTexture();
    void bindTexture(GLuint textureUnit = 0) const;
private:
    int width, height, nrChannels;
    unsigned char* data;
    unsigned int textureID;
};