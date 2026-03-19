# OpenGL 3D 渲染器
## 项目介绍
本项目是基于现代OpenGL实现轻量级3D实时渲染器，从零搭建渲染工程，核心用于夯实计算机图形学基础与实时渲染管线原理，实现从“顶点输入到片源输出”的完整渲染流程
项目从零搭建渲染环境，实现了3D坐标变换、模型加载、纹理映射、光照计算等核心功能

## 技术栈
- C++
- OpenGL
- GLSL
- CMake
- GLM
- GLFW
- stb_image

## 已实现功能
- OpenGL环境搭建与窗口系统
- 封装VAO、VBO、Shader、Texture模块
- MVP矩阵坐标变换
- 自由相机控制系统
- 纹理映射与Mipmap
- Blinn-Phong光照模型
- 深度测试、背面剔除

## 编译与运行
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## 运行截图
![result](./result/result.png)