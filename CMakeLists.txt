cmake_minimum_required(VERSION 3.20)

project(Account_Database)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# ==========================================
# GLFW
# ==========================================

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

add_subdirectory(
        ${CMAKE_SOURCE_DIR}/external/glfw
)


# ==========================================
# Dear ImGui
# ==========================================

set(IMGUI_DIR
        ${CMAKE_SOURCE_DIR}/external/imgui
)

set(IMGUI_SOURCES

        # Core ImGui
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp

        # GLFW backend
        ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp

        # OpenGL3 backend
        ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)


# ==========================================
# Bank Management System
# ==========================================

add_executable(Account_Database

        # GUI entry point
        WIN32 gui.cpp

        # Banking system
        src/Account.cpp
        src/Bank.cpp
        src/Transaction.cpp

        # Dear ImGui
        ${IMGUI_SOURCES}
)


# ==========================================
# Include directories
# ==========================================

target_include_directories(Account_Database PRIVATE

        # Banking system headers
        ${CMAKE_SOURCE_DIR}/include

        # Dear ImGui
        ${IMGUI_DIR}
        ${IMGUI_DIR}/backends

        # GLFW
        ${CMAKE_SOURCE_DIR}/external/glfw/include
)


# ==========================================
# Libraries
# ==========================================

target_link_libraries(Account_Database PRIVATE

        # GLFW
        glfw

        # OpenGL / Windows libraries
        opengl32
        gdi32
        user32
        shell32
)