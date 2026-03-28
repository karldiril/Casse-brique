cmake_minimum_required(VERSION 3.15)
project(Breakout)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)
link_directories(lib)

add_executable(Breakout main.cpp)
target_link_libraries(Breakout
        raylib
        "-framework CoreVideo"
        "-framework IOKit"
        "-framework Cocoa"
        "-framework GLUT"
        "-framework OpenGL"
)