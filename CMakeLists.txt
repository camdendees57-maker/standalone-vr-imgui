cmake_minimum_required(VERSION 3.18)
project(vr_imgui)

set(CMAKE_CXX_STANDARD 17)

set(IMGUI_SOURCES
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_vulkan.cpp
    imgui/backends/imgui_impl_opengl3.cpp
)

add_library(vr_imgui SHARED
    vr_imgui.cpp
    ${IMGUI_SOURCES}
)

target_include_directories(vr_imgui PRIVATE
    ${CMAKE_SOURCE_DIR}/imgui
    ${CMAKE_SOURCE_DIR}/imgui/backends
    ${CMAKE_SOURCE_DIR}/openxr
)

target_link_libraries(vr_imgui
    android
    log
    vulkan
    GLESv3
    EGL
)
