cmake_minimum_required(VERSION 3.20)

project(Account_Database LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# ==========================================
# raylib (FetchContent)
# ==========================================

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)


# ==========================================
# Bank Management System
# ==========================================

add_executable(Account_Database WIN32

        # GUI entry point
        gui.cpp

        # Banking system
        src/Account.cpp
        src/Bank.cpp
        src/Transaction.cpp
)


# ==========================================
# Include directories
# ==========================================

target_include_directories(Account_Database PRIVATE

        # Banking system headers
        ${CMAKE_SOURCE_DIR}/include
)


# ==========================================
# Libraries
# ==========================================

target_link_libraries(Account_Database PRIVATE

        # raylib
        raylib
)

if(WIN32)
    target_link_libraries(Account_Database PRIVATE
            winmm
            gdi32
            user32
            shell32
            opengl32
    )
endif()
