cmake_minimum_required(VERSION 3.16)
# Working title. To rename: change it here and TITLE in src/config.h
project(goty LANGUAGES C CXX)  # 👉 🏷️ game name

set(CMAKE_CXX_STANDARD 17)  # 👉 📘 C++ version
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # editor autocomplete (clangd)

# Optimized by default
if(NOT CMAKE_BUILD_TYPE)  # 👉 ⚡ optimized by default
    set(CMAKE_BUILD_TYPE Release)
endif()
option(NATIVE_CPU "Tune for this PC's CPU. Turn OFF before sharing the game" ON)  # 👉 🧠 tune for your CPU

find_package(raylib REQUIRED)  # 👉 📦 find raylib

# Every .cpp in src/ is picked up automatically: just drop new files in
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)  # 👉 📂 picks up every .cpp
add_executable(${PROJECT_NAME} ${SOURCES})  # 👉 🔨 build the game

target_include_directories(${PROJECT_NAME} PRIVATE src)
target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE third_party/raygui third_party/cgltf)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
if(NATIVE_CPU)
    target_compile_options(${PROJECT_NAME} PRIVATE -march=native)
endif()

# Link-time optimization: lets the compiler optimize across .cpp files
include(CheckIPOSupported)
check_ipo_supported(RESULT LTO_OK)  # 👉 🔗 optimize across files
if(LTO_OK)
    set_property(TARGET ${PROJECT_NAME} PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
endif()

# A link, not a copy: edit a model or shader and just relaunch
file(CREATE_LINK ${CMAKE_SOURCE_DIR}/assets ${CMAKE_BINARY_DIR}/assets SYMBOLIC)  # 👉 🪢 link the assets folder
