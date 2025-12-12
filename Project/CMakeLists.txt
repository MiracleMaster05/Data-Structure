cmake_minimum_required(VERSION 3.10)
project(RTSGameDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Project
    src/main.cpp
    src/map.cpp
    src/base.cpp
    src/unit.cpp
    src/pathfinding.cpp
    src/world.cpp
)

target_include_directories(Project PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 如果在 Windows + MSVC 下，链接 WinSock 库（Boost.Asio 用到）
if (MSVC)
    target_link_libraries(Project PRIVATE ws2_32)
endif()
