cmake_minimum_required(VERSION 3.21)
project(RobloxStudioLite VERSION 0.2.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets Xml OpenGLWidgets Network)
qt_add_executable(RobloxStudioLite
    src/main.cpp src/MainWindow.cpp src/MainWindow.h
    src/RbxlxDocument.cpp src/RbxlxDocument.h
    src/SceneView.cpp src/SceneView.h
)
target_link_libraries(RobloxStudioLite PRIVATE Qt6::Widgets Qt6::Xml Qt6::OpenGLWidgets Qt6::Network)
if(WIN32)
  set_target_properties(RobloxStudioLite PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
