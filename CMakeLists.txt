cmake_minimum_required(VERSION 3.15)
project(void-sweeper)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(void-sweeper main.cpp)

# 链接文件系统库（对于某些旧版本的CMake可能需要）
if(MSVC)
    target_link_libraries(void-sweeper PRIVATE stdc++fs)
else()
    target_link_libraries(void-sweeper PRIVATE stdc++fs)
endif()
