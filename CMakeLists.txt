cmake_minimum_required(VERSION 3.21)
project(file-manager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(file-manager
    src/main.cpp
    src/FileTree.h
    src/FileTree.cpp
    src/Preview.h
    src/Preview.cpp
    src/previews/FilePreview.h
    src/previews/ImagePreview.h
    src/previews/ImagePreview.cpp
    src/previews/TextPreview.h
    src/previews/TextPreview.cpp
    src/keybinds.h
    src/keybinds.cpp
)
target_link_libraries(file-manager PRIVATE Qt6::Widgets)
target_compile_options(file-manager PRIVATE -Wall -Wextra)