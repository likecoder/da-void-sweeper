#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace fs = std::filesystem;

class VoidSweeper {
private:
    // 配置参数
    bool dryRun;                     // 预演模式
    bool recursive;                  // 递归模式
    std::set<std::string> ignoreFiles; // 垃圾文件列表
    std::set<std::string> protectDirs;  // 保护目录列表
    
    // 统计信息
    size_t totalDirectories;         // 扫描的目录总数
    size_t deletedDirectories;       // 成功删除的目录数
    size_t failedDeletions;          // 删除失败的次数
    
    // 检查路径是否为根目录
    bool isRootDirectory(const fs::path& path) const {
        try {
            return fs::is_directory(path) && fs::canonical(path) == fs::canonical(path.parent_path());
        } catch (...) {
            return false;
        }
    }
    
    // 检查目录是否在保护列表中
    bool isProtectedDirectory(const fs::path& path) const {
        std::string dirName = path.filename().string();
        std::transform(dirName.begin(), dirName.end(), dirName.begin(), ::tolower);
        
        return protectDirs.find(dirName) != protectDirs.end();
    }
    
    // 清理目录中的垃圾文件
    bool cleanJunkFiles(const fs::path& directory) {
        bool allFilesRemoved = true;
        
        try {
            for (const auto& entry : fs::directory_iterator(directory)) {
                if (fs::is_regular_file(entry)) {
                    std::string fileName = entry.path().filename().string();
                    std::transform(fileName.begin(), fileName.end(), fileName.begin(), ::tolower);
                    
                    if (ignoreFiles.find(fileName) != ignoreFiles.end()) {
                        if (dryRun) {
                            std::cout << "[预演] 将删除垃圾文件: " << entry.path() << std::endl;
                        } else {
                            try {
                                fs::remove(entry.path());
                            } catch (const fs::filesystem_error& e) {
                                std::cerr << "[警告] 无法删除垃圾文件 " << entry.path() << ": " << e.what() << std::endl;
                                allFilesRemoved = false;
                            }
                        }
                    } else {
                        // 存在非垃圾文件
                        allFilesRemoved = false;
                    }
                } else if (fs::is_directory(entry)) {
                    // 存在子目录，不处理
                    allFilesRemoved = false;
                }
            }
        } catch (const fs::filesystem_error& e) {
            std::cerr << "[警告] 无法访问目录 " << directory << ": " << e.what() << std::endl;
            allFilesRemoved = false;
        }
        
        return allFilesRemoved;
    }
    
    // 递归清理目录（后序遍历）
    bool cleanDirectory(const fs::path& directory) {
        totalDirectories++;
        
        // 检查是否为根目录
        if (isRootDirectory(directory)) {
            std::cerr << "[错误] 禁止扫描根目录: " << directory << std::endl;
            return false;
        }
        
        // 检查是否在保护列表中
        if (isProtectedDirectory(directory)) {
            return false;
        }
        
        bool canDelete = true;
        
        try {
            // 首先递归处理所有子目录
            for (const auto& entry : fs::directory_iterator(directory)) {
                if (fs::is_directory(entry)) {
                    if (!cleanDirectory(entry.path())) {
                        canDelete = false;
                    }
                }
            }
            
            // 处理完子目录后，检查当前目录
            if (canDelete) {
                // 检查目录是否为空或仅包含垃圾文件
                bool isEmpty = true;
                
                for (const auto& entry : fs::directory_iterator(directory)) {
                    if (fs::is_regular_file(entry)) {
                        isEmpty = false;
                        break;
                    } else if (fs::is_directory(entry)) {
                        isEmpty = false;
                        break;
                    }
                }
                
                if (isEmpty) {
                    // 目录为空，可以删除
                    if (dryRun) {
                        std::cout << "[预演] 将删除空目录: " << directory << std::endl;
                    } else {
                        try {
                            fs::remove(directory);
                            deletedDirectories++;
                        } catch (const fs::filesystem_error& e) {
                            std::cerr << "[警告] 无法删除目录 " << directory << ": " << e.what() << std::endl;
                            failedDeletions++;
                            canDelete = false;
                        }
                    }
                } else {
                    // 目录不为空，检查是否仅包含垃圾文件
                    if (cleanJunkFiles(directory)) {
                        // 清理垃圾文件后目录变为空，可以删除
                        if (dryRun) {
                            std::cout << "[预演] 将删除伪空目录: " << directory << std::endl;
                        } else {
                            try {
                                fs::remove(directory);
                                deletedDirectories++;
                            } catch (const fs::filesystem_error& e) {
                                std::cerr << "[警告] 无法删除目录 " << directory << ": " << e.what() << std::endl;
                                failedDeletions++;
                                canDelete = false;
                            }
                        }
                    } else {
                        canDelete = false;
                    }
                }
            }
        } catch (const fs::filesystem_error& e) {
            std::cerr << "[警告] 无法访问目录 " << directory << ": " << e.what() << std::endl;
            canDelete = false;
        }
        
        return canDelete;
    }
    
    // 显示帮助信息
    void showHelp() const {
        std::cout << "智能空文件夹清理工具 (Void Sweeper)\n";
        std::cout << "用法: void-sweeper [选项] <目录路径>\n\n";
        std::cout << "选项:\n";
        std::cout << "  -h, --help     显示此帮助信息\n";
        std::cout << "  -e, --execute  执行实际删除操作（默认仅预演）\n";
        std::cout << "  -r, --recursive 递归扫描子目录（默认启用）\n";
        std::cout << "  -i, --ignore <文件> 添加垃圾文件到忽略列表\n";
        std::cout << "  -p, --protect <目录> 添加目录到保护列表\n";
        std::cout << "\n示例:\n";
        std::cout << "  void-sweeper C:\\Temp          # 预演清理C:\\Temp目录\n";
        std::cout << "  void-sweeper -e C:\\Temp       # 执行清理C:\\Temp目录\n";
        std::cout << "  void-sweeper -i Thumbs.db C:\\Temp  # 添加Thumbs.db到垃圾文件列表\n";
        std::cout << "\n默认垃圾文件列表:\n";
        for (const auto& file : ignoreFiles) {
            std::cout << "  - " << file << std::endl;
        }
        std::cout << "\n默认保护目录列表:\n";
        for (const auto& dir : protectDirs) {
            std::cout << "  - " << dir << std::endl;
        }
    }
    
public:
    VoidSweeper() : dryRun(true), recursive(true), totalDirectories(0), deletedDirectories(0), failedDeletions(0) {
        // 初始化默认垃圾文件列表
        ignoreFiles = {
            "thumbs.db",
            ".ds_store",
            "desktop.ini",
            "$recycle.bin",
            "system volume information",
            "temp",
            "tmp"
        };
        
        // 初始化默认保护目录列表
        protectDirs = {
            "windows",
            "program files",
            "program files (x86)",
            "programdata",
            "users",
            "appdata",
            "local settings",
            "my documents",
            "my pictures",
            "my music",
            "my videos"
        };
    }
    
    // 解析命令行参数
    bool parseArguments(int argc, char* argv[]) {
        std::vector<std::string> args(argv, argv + argc);
        std::string targetPath;
        
        for (size_t i = 1; i < args.size(); ++i) {
            std::string arg = args[i];
            
            if (arg == "-h" || arg == "--help") {
                showHelp();
                return false;
            } else if (arg == "-e" || arg == "--execute") {
                dryRun = false;
            } else if (arg == "-r" || arg == "--recursive") {
                recursive = true;
            } else if (arg == "-i" || arg == "--ignore") {
                if (i + 1 < args.size()) {
                    std::string fileName = args[++i];
                    std::transform(fileName.begin(), fileName.end(), fileName.begin(), ::tolower);
                    ignoreFiles.insert(fileName);
                } else {
                    std::cerr << "[错误] -i选项需要指定文件名" << std::endl;
                    return false;
                }
            } else if (arg == "-p" || arg == "--protect") {
                if (i + 1 < args.size()) {
                    std::string dirName = args[++i];
                    std::transform(dirName.begin(), dirName.end(), dirName.begin(), ::tolower);
                    protectDirs.insert(dirName);
                } else {
                    std::cerr << "[错误] -p选项需要指定目录名" << std::endl;
                    return false;
                }
            } else if (targetPath.empty()) {
                targetPath = arg;
            } else {
                std::cerr << "[错误] 未知参数: " << arg << std::endl;
                showHelp();
                return false;
            }
        }
        
        if (targetPath.empty()) {
            std::cerr << "[错误] 必须指定目标目录" << std::endl;
            showHelp();
            return false;
        }
        
        try {
            fs::path path(targetPath);
            if (!fs::exists(path)) {
                std::cerr << "[错误] 目录不存在: " << targetPath << std::endl;
                return false;
            }
            if (!fs::is_directory(path)) {
                std::cerr << "[错误] 不是目录: " << targetPath << std::endl;
                return false;
            }
            
            // 开始清理
            if (dryRun) {
                std::cout << "=== 预演模式 ===\n";
                std::cout << "以下操作将被执行，但不会实际修改磁盘\n\n";
            } else {
                std::cout << "=== 执行模式 ===\n";
                std::cout << "警告: 此操作将永久删除文件和目录！\n\n";
                
                // 确认用户操作
                std::string confirm;
                std::cout << "请输入 'YES' 确认执行: ";
                std::cin >> confirm;
                
                if (confirm != "YES") {
                    std::cout << "操作已取消" << std::endl;
                    return false;
                }
            }
            
            std::cout << "开始扫描目录: " << fs::canonical(path) << std::endl;
            cleanDirectory(path);
            
            // 显示统计信息
            std::cout << "\n=== 清理完成 ===\n";
            std::cout << "扫描目录总数: " << totalDirectories << std::endl;
            std::cout << "成功删除目录: " << deletedDirectories << std::endl;
            std::cout << "删除失败次数: " << failedDeletions << std::endl;
            
        } catch (const std::exception& e) {
            std::cerr << "[错误] " << e.what() << std::endl;
            return false;
        }
        
        return true;
    }
};

#include <windows.h>

int main(int argc, char* argv[]) {
    // 设置控制台输出编码为UTF-8
    SetConsoleOutputCP(CP_UTF8);
    
    try {
        VoidSweeper sweeper;
        if (!sweeper.parseArguments(argc, argv)) {
            return 1;
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[严重错误] " << e.what() << std::endl;
        return 2;
    }
}