cmake_minimum_required(VERSION 3.16)

# 添加测试可执行文件
add_executable(void_sweeper_tests test_void_sweeper.cpp)

# 链接到主程序库
target_link_libraries(void_sweeper_tests PRIVATE void_sweeper)

# 设置包含目录
target_include_directories(void_sweeper_tests PRIVATE ../include)

# 添加测试
add_test(NAME void_sweeper_tests COMMAND void_sweeper_tests)
