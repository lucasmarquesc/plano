cmake_minimum_required(VERSION 4.1)
project(plano)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(plano
        main.cpp
        /home/unir3/external/glad/src/glad.c


)

target_include_directories(plano PRIVATE
        /home/unir3/external/glad/include
)

target_link_libraries(plano PRIVATE
        OpenGL::GL
        glfw
)