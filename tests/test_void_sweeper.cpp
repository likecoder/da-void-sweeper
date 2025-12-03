#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <cstdlib>
#include <stdexcept>

namespace fs = std::filesystem;

// 创建测试目录结构
void createTestDirectoryStructure(const fs::path& testRoot) {
    // 创建空目录
    fs::create_directories(testRoot / "empty_dir");
    
    // 创建嵌套空目录
    fs::create_directories(testRoot / "nested_empty_dir" / "level1" / "level2" / "level3");
    
    // 创建包含垃圾文件的目录
    fs::create_directories(testRoot / "junk_files_dir");
    std::ofstream(testRoot / "junk_files_dir" / "Thumbs.db").close();
    std::ofstream(testRoot / "junk_files_dir" / ".DS_Store").close();
    
    // 创建包含垃圾文件和正常文件的目录
    fs::create_directories(testRoot / "mixed_files_dir");
    std::ofstream(testRoot / "mixed_files_dir" / "Thumbs.db").close();
    std::ofstream(testRoot / "mixed_files_dir" / "important.txt") << "This is important content" << std::endl;
    
    // 创建保护目录
    fs::create_directories(testRoot / "windows");
    std::ofstream(testRoot / "windows" / "system_file.dll").close();
    
    // 创建包含子目录的目录
    fs::create_directories(testRoot / "parent_dir" / "child_dir");
    std::ofstream(testRoot / "parent_dir" / "child_dir" / "file.txt").close();
}

// 清理测试目录
void cleanupTestDirectory(const fs::path& testRoot) {
    if (fs::exists(testRoot)) {
        fs::remove_all(testRoot);
    }
}

// 运行测试
int runTest(const std::string& testName, const std::string& command) {
    std::cout << "\n=== 测试: " << testName << " ===\n";
    std::cout << "命令: " << command << std::endl;
    
    int result = std::system(command.c_str());
    
    std::cout << "测试结果: " << (result == 0 ? "通过" : "失败") << " (返回码: " << result << ")" << std::endl;
    
    return result;
}

int main() {
    try {
        // 创建测试根目录
        fs::path testRoot = fs::temp_directory_path() / "void_sweeper_test";
        
        std::cout << "测试根目录: " << testRoot << std::endl;
        
        // 创建测试目录结构
        createTestDirectoryStructure(testRoot);
        
        // 获取可执行文件路径
        fs::path exePath = fs::current_path() / "bin" / "void-sweeper.exe";
        
        if (!fs::exists(exePath)) {
            std::cerr << "错误: 可执行文件不存在: " << exePath << std::endl;
            cleanupTestDirectory(testRoot);
            return 1;
        }
        
        std::string exeStr = exePath.string();
        std::string testRootStr = testRoot.string();
        
        // 测试1: 预演模式测试
        int test1 = runTest("预演模式测试", exeStr + " \"" + testRootStr + "\"");
        
        // 测试2: 执行模式测试（需要用户确认，这里跳过）
        // int test2 = runTest("执行模式测试", exeStr + " -e \"" + testRootStr + "\"");
        
        // 测试3: 忽略文件测试
        int test3 = runTest("忽略文件测试", exeStr + " -i test.txt \"" + testRootStr + "\"");
        
        // 测试4: 保护目录测试
        int test4 = runTest("保护目录测试", exeStr + " -p test_protect_dir \"" + testRootStr + "\"");
        
        // 清理测试目录
        cleanupTestDirectory(testRoot);
        
        // 统计测试结果
        int passed = 0;
        int total = 3; // 跳过测试2
        
        if (test1 == 0) passed++;
        if (test3 == 0) passed++;
        if (test4 == 0) passed++;
        
        std::cout << "\n=== 测试总结 ===\n";
        std::cout << "通过测试: " << passed << "/" << total << std::endl;
        
        return passed == total ? 0 : 1;
        
    } catch (const std::exception& e) {
        std::cerr << "测试错误: " << e.what() << std::endl;
        return 1;
    }
}