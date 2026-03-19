#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Shader {
public:
    Shader(const char* vertexPath, const char* fragmentPath);
    ~Shader();
    void use();
    void checkErrors(unsigned int shader, std::string type);
    void setMat4(const std::string& name, const float* value) const;
    void setVec3(const std::string& name, const float* value) const;
    void setFloat(const std::string& name, float value) const;
    void setInt(const std::string& name, int value) const;
    void setBool(const std::string& name, bool value) const;
private:
    unsigned int ID;
};