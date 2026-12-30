cmake_minimum_required(VERSION 3.21)
project(file-manager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets PdfWidgets)
qt_standard_project_setup()

qt_add_executable(file-manager
    src/main.cpp
    src/FileTree.cpp
    src/Preview.cpp
    src/previews/image/ImagePreview.cpp
    src/previews/pdf/PdfPreview.cpp
    src/previews/text/TextPreview.cpp
    src/keybinds.cpp
)
target_link_libraries(file-manager PRIVATE Qt6::Widgets Qt6::PdfWidgets)
target_compile_options(file-manager PRIVATE -Wall -Wextra)