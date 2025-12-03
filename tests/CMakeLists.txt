cmake_minimum_required(VERSION 3.15)

# 添加测试可执行文件
add_executable(test_void_sweeper test_void_sweeper.cpp)

# 设置C++标准
target_compile_features(test_void_sweeper PRIVATE cxx_std_17)
set_target_properties(test_void_sweeper PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# 编译选项
if(MSVC)
    target_compile_options(test_void_sweeper PRIVATE /W4 /WX)
else()
    target_compile_options(test_void_sweeper PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# 查找Boost库
target_link_libraries(test_void_sweeper PRIVATE Boost::filesystem Boost::system)

# 如果是C++17且支持filesystem，使用标准库
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL "8")
    target_link_libraries(test_void_sweeper PRIVATE stdc++fs)
elif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL "7")
    target_link_libraries(test_void_sweeper PRIVATE c++fs)
endif()

# 添加测试
tenable_testing()
add_test(NAME test_void_sweeper COMMAND test_void_sweeper)

# 安装配置
install(TARGETS test_void_sweeper
    RUNTIME DESTINATION bin
)