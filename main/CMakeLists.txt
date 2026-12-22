cmake_minimum_required(VERSION 3.16)
project(Kod CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(Kod
    src/main.cpp
    src/syntaxhighlighting/sh.cpp
    src/gui/gui.cpp
    src/lsp/lsp.cpp
    src/saves/saves.cpp
    res/ImGui/imgui.cpp
    res/ImGui/TextEditor.cpp
    res/ImGui/imgui_stdlib.cpp
    res/ImGui/imgui_draw.cpp
    res/ImGui/imgui_tables.cpp
    res/ImGui/imgui_widgets.cpp
    res/ImGui/imgui_impl_glfw.cpp
    res/ImGui/imgui_impl_opengl3.cpp
)

target_include_directories(Kod PRIVATE
    res/ImGui
    src/gui
    src/saves
    src/lsp
    src/syntaxhighlighting
)

target_link_libraries(Kod PRIVATE glfw OpenGL::GL)