#include "void_sweeper.hpp"
#include <iostream>
#include <cassert>
#include <vector>
#include <string>

using namespace std;
using namespace void_sweeper;

void test_is_root_directory() {
    cout << "测试 is_root_directory..." << endl;
    
    // 测试Windows根目录
    assert(utils::is_root_directory("C:\"));
    assert(utils::is_root_directory("D:/"));
    assert(!utils::is_root_directory("C:\Windows"));
    assert(!utils::is_root_directory("C:\\Temp\\Test"));
    
    // 测试Unix-like根目录
    assert(utils::is_root_directory("/"));
    assert(!utils::is_root_directory("/home"));
    assert(!utils::is_root_directory("/tmp/test"));
    
    cout << "✓ is_root_directory 测试通过" << endl;
}

void test_is_protected() {
    cout << "测试 is_protected..." << endl;
    
    CleanupOptions options = VoidSweeper::get_default_options();
    VoidSweeper sweeper(options);
    
    // 测试默认受保护目录
    assert(sweeper.is_protected("System Volume Information"));
    assert(sweeper.is_protected("$Recycle.Bin"));
    assert(sweeper.is_protected("Program Files"));
    assert(sweeper.is_protected("Windows"));
    
    // 测试不区分大小写
    assert(sweeper.is_protected("system volume information"));
    assert(sweeper.is_protected("WINDOWS"));
    
    // 测试非受保护目录
    assert(!sweeper.is_protected("Documents"));
    assert(!sweeper.is_protected("Downloads"));
    assert(!sweeper.is_protected("Test"));
    
    cout << "✓ is_protected 测试通过" << endl;
}

void test_is_garbage_file() {
    cout << "测试 is_garbage_file..." << endl;
    
    CleanupOptions options = VoidSweeper::get_default_options();
    VoidSweeper sweeper(options);
    
    // 测试精确匹配
    assert(sweeper.is_garbage_file("Thumbs.db"));
    assert(sweeper.is_garbage_file("desktop.ini"));
    assert(sweeper.is_garbage_file(".DS_Store"));
    
    // 测试通配符匹配
    assert(sweeper.is_garbage_file("tempfile.tmp"));
    assert(sweeper.is_garbage_file("document.temp"));
    assert(sweeper.is_garbage_file("image.jpg.bak"));
    assert(sweeper.is_garbage_file("script.pyc"));
    assert(sweeper.is_garbage_file("server.log"));
    
    // 测试不区分大小写
    assert(sweeper.is_garbage_file("THUMBS.DB"));
    assert(sweeper.is_garbage_file("DESKTOP.INI"));
    assert(sweeper.is_garbage_file("FILE.TMP"));
    
    // 测试非垃圾文件
    assert(!sweeper.is_garbage_file("document.txt"));
    assert(!sweeper.is_garbage_file("photo.jpg"));
    assert(!sweeper.is_garbage_file("data.csv"));
    
    cout << "✓ is_garbage_file 测试通过" << endl;
}

void test_default_options() {
    cout << "测试 get_default_options..." << endl;
    
    CleanupOptions options = VoidSweeper::get_default_options();
    
    // 测试默认设置
    assert(options.dry_run == true);
    assert(options.delete_garbage_files == true);
    
    // 测试默认垃圾文件模式
    assert(!options.garbage_patterns.empty());
    assert(find(options.garbage_patterns.begin(), options.garbage_patterns.end(), "Thumbs.db") != options.garbage_patterns.end());
    assert(find(options.garbage_patterns.begin(), options.garbage_patterns.end(), "*.tmp") != options.garbage_patterns.end());
    assert(find(options.garbage_patterns.begin(), options.garbage_patterns.end(), ".DS_Store") != options.garbage_patterns.end());
    
    // 测试默认受保护目录
    assert(!options.protected_dirs.empty());
    assert(find(options.protected_dirs.begin(), options.protected_dirs.end(), "Windows") != options.protected_dirs.end());
    assert(find(options.protected_dirs.begin(), options.protected_dirs.end(), "Program Files") != options.protected_dirs.end());
    
    cout << "✓ get_default_options 测试通过" << endl;
}

void test_custom_options() {
    cout << "测试自定义选项..." << endl;
    
    CleanupOptions options;
    options.dry_run = false;
    options.delete_garbage_files = false;
    options.garbage_patterns = {"*.log", "*.tmp", "custom_garbage"};
    options.protected_dirs = {"MyProtectedDir", "ImportantData"};
    
    VoidSweeper sweeper(options);
    
    // 测试自定义垃圾文件模式
    assert(sweeper.is_garbage_file("app.log"));
    assert(sweeper.is_garbage_file("temp.tmp"));
    assert(sweeper.is_garbage_file("custom_garbage"));
    assert(!sweeper.is_garbage_file("Thumbs.db")); // 不在自定义列表中
    
    // 测试自定义受保护目录
    assert(sweeper.is_protected("MyProtectedDir"));
    assert(sweeper.is_protected("ImportantData"));
    assert(!sweeper.is_protected("Windows")); // 不在自定义列表中
    
    cout << "✓ 自定义选项测试通过" << endl;
}

int main() {
    cout << "=== Void Sweeper 单元测试 ===" << endl;
    cout << endl;
    
    try {
        test_is_root_directory();
        cout << endl;
        
        test_is_protected();
        cout << endl;
        
        test_is_garbage_file();
        cout << endl;
        
        test_default_options();
        cout << endl;
        
        test_custom_options();
        cout << endl;
        
        cout << "=== 所有测试通过！ ===" << endl;
        return 0;
    } catch (const exception& e) {
        cerr << "测试失败: " << e.what() << endl;
        return 1;
    } catch (...) {
        cerr << "测试失败: 未知异常" << endl;
        return 1;
    }
}
