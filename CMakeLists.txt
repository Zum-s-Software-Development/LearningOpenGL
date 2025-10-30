cmake_minimum_required(VERSION 3.10)
project(MotorGrafico VERSION 1.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm REQUIRED)

# Añade el ejecutable con main.cpp Y el nuevo archivo glad.c
add_executable(MiMotor main.cpp src/glad.c)

# Añade la nueva carpeta 'include' a las rutas de búsqueda
target_include_directories(MiMotor PRIVATE include)

target_link_libraries(MiMotor PRIVATE glfw OpenGL::GL glm::glm)
