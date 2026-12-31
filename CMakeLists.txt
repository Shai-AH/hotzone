cmake_minimum_required(VERSION 3.15)
project(Hotzone)

set(CMAKE_CXX_STANDARD 17)

# Include Raylib headers
include_directories(C:/raylib/include)

# Link Raylib library
link_directories(C:/raylib/lib)

# Source files
add_executable(Hotzone main.cpp)

# Link libraries
target_link_libraries(Hotzone raylib opengl32 gdi32 winmm)
