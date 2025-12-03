cmake_minimum_required(VERSION 3.15)

# 项目名称和版本
project(VoidSweeper VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# 查找Boost库（用于文件系统操作，C++17的filesystem在某些系统可能需要链接）
find_package(Boost 1.65.0 COMPONENTS filesystem system REQUIRED)

# 添加可执行文件
add_executable(void-sweeper src/main.cpp)

# 包含目录
target_include_directories(void-sweeper
    PRIVATE
        ${Boost_INCLUDE_DIRS}
)

# 链接库
target_link_libraries(void-sweeper
    PRIVATE
        ${Boost_LIBRARIES}
)

# 如果是C++17且支持filesystem，使用标准库
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL "8")
    target_link_libraries(void-sweeper PRIVATE stdc++fs)
elif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL "7")
    target_link_libraries(void-sweeper PRIVATE c++fs)
endif()

# 安装配置
install(TARGETS void-sweeper
    RUNTIME DESTINATION bin
)

# 测试配置
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()