cmake_minimum_required(VERSION 3.25)
project(Minecraft)

set(CMAKE_CXX_STANDARD 23)

include_directories("./include")
link_directories("./lib")

add_executable(Minecraft "main.cpp" "src/glad.c" "src/stb_image.cpp")

target_link_libraries(Minecraft glfw3 opengl32)
