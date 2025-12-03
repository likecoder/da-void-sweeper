cmake_minimum_required(VERSION 3.16)
project(void_sweeper CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 设置编译选项
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror)
endif()

# 查找源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/*.hpp")

# 创建可执行文件
add_executable(void_sweeper ${SOURCES} ${HEADERS})

# 设置包含目录
target_include_directories(void_sweeper PRIVATE include)

# 安装目标
install(TARGETS void_sweeper DESTINATION bin)

# 添加测试
enable_testing()
add_subdirectory(tests)
