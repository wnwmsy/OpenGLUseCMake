cmake_minimum_required(VERSION 3.10)
project(3DBasicShaderProject)

set(CMAKE_CXX_STANDARD 17)

file(GLOB SOURCES "${CMAKE_SOURCE_DIR}/src/sourceFile/*.cpp")

add_executable(3DBasicShaderProject ${SOURCES} src/main.cpp src/sourceFile/glad.c)

target_include_directories(3DBasicShaderProject PRIVATE ${CMAKE_SOURCE_DIR}/src/headFile)

target_include_directories(3DBasicShaderProject PRIVATE ${CMAKE_SOURCE_DIR}/dependenices/include)

find_package(OpenGL REQUIRED)
target_link_libraries(3DBasicShaderProject PRIVATE OpenGL::GL)
target_link_libraries(3DBasicShaderProject PRIVATE opengl32)
target_link_libraries(3DBasicShaderProject PRIVATE ${CMAKE_SOURCE_DIR}/dependenices/lib/glfw3dll.lib)
target_link_libraries(3DBasicShaderProject PRIVATE ${CMAKE_SOURCE_DIR}/dependenices/lib/assimp-vc143-mt.lib)

set(DLL_DIR "${CMAKE_SOURCE_DIR}/dependenices/dll")
file(GLOB DLL_FILES "${DLL_DIR}/*.dll")
foreach(DLL_FILE ${DLL_FILES})
    configure_file(${DLL_FILE} ${CMAKE_CURRENT_BINARY_DIR}/Debug COPYONLY)
endforeach()

set(ASSETS_DIR "${CMAKE_BINARY_DIR}/Debug/assets")
file(REMOVE_RECURSE "${ASSETS_DIR}")

file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR}/Debug)