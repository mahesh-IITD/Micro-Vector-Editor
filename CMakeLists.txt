cmake_minimum_required(VERSION 3.10)
project(VectorEditor)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

# define sources
set(SOURCES 
    src/main.cpp
    src/graphicsObject.cpp
    src/circle.cpp
    src/rectangle.cpp
    src/parser.cpp
    src/canvas_part1.cpp
    src/canvas_part2.cpp
    src/canvas_part3.cpp
    src/freehand.cpp
    src/mainwindow.cpp
    src/textObject.cpp
    src/roundedRectangle.cpp
    src/hexagon.cpp
    src/line.cpp)
add_executable(VectorEditor ${SOURCES})

#link libraries
target_link_libraries(VectorEditor Qt6::Widgets)