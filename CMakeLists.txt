cmake_minimum_required(VERSION 3.20)

project(NovaUI VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra)

# X11
find_package(X11 REQUIRED)
find_package(Freetype REQUIRED)

# NovaUI Library
add_library(NovaUI
    src/Application.cpp
    src/Text.cpp
    src/Column.cpp 
    src/Row.cpp
    src/FontManager.cpp
    src/X11NodeRenderAdapter.cpp
    src/BorderManager.cpp
    src/Button.cpp
    src/FontResourceManager.cpp
)

target_include_directories(NovaUI PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(NovaUI PUBLIC
    X11::X11
    Freetype::Freetype
)

# Example Application
add_executable(NovaUIExample
    examples/main.cpp
)

target_link_libraries(NovaUIExample PRIVATE
    NovaUI
)
