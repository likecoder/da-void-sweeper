#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <algorithm>
#include <set>

namespace fs = std::filesystem;

class VoidSweeper {
public:
    VoidSweeper(bool dryRun = true) 
        : dryRun(dryRun)
        , totalDirectories(0)
        , deletedDirectories(0) {
        // 初始化垃圾文件列表
        garbageFiles.insert("Thumbs.db");
        garbageFiles.insert(".DS_Store");
        garbageFiles.insert("desktop.ini");
        
        // 初始化敏感目录黑名单
        blacklistDirectories.insert("System Volume Information");
        blacklistDirectories.insert("$Recycle.Bin");
        blacklistDirectories.insert("Program Files");
        blacklistDirectories.insert("Program Files (x86)");
        blacklistDirectories.insert("Windows");
    }
    
    // 设置扫描根目录
    bool setRootDirectory(const std::string& path) {
        fs::path rootPath(path);
        
        // 检查是否为磁盘根目录
        if (rootPath.has_root_name() && !rootPath.has_relative_path()) {
            std::cerr << "错误：不允许将磁盘根目录设为扫描目标！" << std::endl;
            return false;
        }
        
        // 检查目录是否存在
        if (!fs::exists(rootPath) || !fs::is_directory(rootPath)) {
            std::cerr << "错误：指定的目录不存在或不是一个有效的目录！" << std::endl;
            return false;
        }
        
        rootDirectory = rootPath;
        return true;
    }
    
    // 启动清理过程
    void startCleanup() {
        if (rootDirectory.empty()) {
            std::cerr << "错误：请先设置扫描根目录！" << std::endl;
            return;
        }
        
        std::cout << "开始扫描目录：" << rootDirectory << std::endl;
        std::cout << "预演模式：" << (dryRun ? "开启" : "关闭") << std::endl;
        std::cout << "----------------------------------------" << std::endl;
        
        // 开始后序遍历
        postOrderTraversal(rootDirectory);
        
        // 输出统计信息
        std::cout << "----------------------------------------" << std::endl;
        std::cout << "扫描完成！" << std::endl;
        std::cout << "总计扫描目录数：" << totalDirectories << std::endl;
        std::cout << "成功删除目录数：" << deletedDirectories << std::endl;
    }
    
    // 设置是否启用预演模式
    void setDryRun(bool enabled) {
        dryRun = enabled;
    }
    
    // 检查是否启用了预演模式
    bool isDryRun() const {
        return dryRun;
    }
    
    // 添加自定义垃圾文件
    void addGarbageFile(const std::string& filename) {
        garbageFiles.insert(filename);
    }
    
    // 添加自定义黑名单目录
    void addBlacklistDirectory(const std::string& dirname) {
        blacklistDirectories.insert(dirname);
    }
    
private:
    // 后序遍历目录
    void postOrderTraversal(const fs::path& currentPath) {
        try {
            // 检查是否为黑名单目录
            if (blacklistDirectories.count(currentPath.filename().string())) {
                std::cout << "跳过黑名单目录：" << currentPath << std::endl;
                return;
            }
            
            totalDirectories++;
            
            // 递归处理所有子目录
            for (const auto& entry : fs::directory_iterator(currentPath)) {
                if (entry.is_directory()) {
                    postOrderTraversal(entry.path());
                }
            }
            
            // 处理当前目录
            processCurrentDirectory(currentPath);
            
        } catch (const fs::filesystem_error& e) {
            std::cerr << "警告：无法访问目录 " << currentPath << "，错误：" << e.what() << std::endl;
        }
    }
    
    // 处理当前目录
    void processCurrentDirectory(const fs::path& currentPath) {
        try {
            // 检查目录是否为空或仅包含垃圾文件
            bool isEmptyOrPseudoEmpty = true;
            std::vector<fs::path> garbageToDelete;
            
            for (const auto& entry : fs::directory_iterator(currentPath)) {
                if (entry.is_directory()) {
                    // 目录不为空，因为还有子目录（但子目录可能已被删除）
                    // 这里需要重新检查是否还有子目录存在
                    isEmptyOrPseudoEmpty = false;
                    break;
                } else if (entry.is_regular_file()) {
                    std::string filename = entry.path().filename().string();
                    if (garbageFiles.count(filename)) {
                        garbageToDelete.push_back(entry.path());
                    } else {
                        // 存在非垃圾文件，不是伪空目录
                        isEmptyOrPseudoEmpty = false;
                        break;
                    }
                } else {
                    // 存在其他类型的文件（如符号链接），不是空目录
                    isEmptyOrPseudoEmpty = false;
                    break;
                }
            }
            
            if (isEmptyOrPseudoEmpty) {
                // 先删除垃圾文件
                for (const auto& garbagePath : garbageToDelete) {
                    if (dryRun) {
                        std::cout << "预演：将删除垃圾文件 " << garbagePath << std::endl;
                    } else {
                        try {
                            fs::remove(garbagePath);
                            std::cout << "已删除垃圾文件 " << garbagePath << std::endl;
                        } catch (const fs::filesystem_error& e) {
                            std::cerr << "警告：无法删除垃圾文件 " << garbagePath << "，错误：" << e.what() << std::endl;
                        }
                    }
                }
                
                // 现在目录是空的，可以删除
                if (dryRun) {
                    std::cout << "预演：将删除空目录 " << currentPath << std::endl;
                } else {
                    try {
                        if (fs::remove(currentPath)) {
                            std::cout << "已删除空目录 " << currentPath << std::endl;
                            deletedDirectories++;
                        } else {
                            std::cerr << "警告：无法删除目录 " << currentPath << "，目录不为空？" << std::endl;
                        }
                    } catch (const fs::filesystem_error& e) {
                        std::cerr << "警告：无法删除目录 " << currentPath << "，错误：" << e.what() << std::endl;
                    }
                }
            }
            
        } catch (const fs::filesystem_error& e) {
            std::cerr << "警告：无法处理目录 " << currentPath << "，错误：" << e.what() << std::endl;
        }
    }
    
    fs::path rootDirectory;               // 扫描根目录
    bool dryRun;                           // 预演模式
    std::set<std::string> garbageFiles;   // 垃圾文件列表
    std::set<std::string> blacklistDirectories; // 黑名单目录
    
    // 统计信息
    int totalDirectories;                  // 总计扫描目录数
    int deletedDirectories;                // 成功删除目录数
};

// 显示帮助信息
void showHelp() {
    std::cout << "智能空文件夹清理工具 (Void Sweeper)" << std::endl;
    std::cout << "使用方法：void-sweeper [选项] <目录路径>" << std::endl;
    std::cout << std::endl;
    std::cout << "选项：" << std::endl;
    std::cout << "  -h, --help          显示帮助信息" << std::endl;
    std::cout << "  -e, --execute       执行实际删除操作（默认是预演模式）" << std::endl;
    std::cout << "  -g, --garbage       添加自定义垃圾文件（可多次使用）" << std::endl;
    std::cout << "  -b, --blacklist     添加自定义黑名单目录（可多次使用）" << std::endl;
    std::cout << std::endl;
    std::cout << "示例：" << std::endl;
    std::cout << "  void-sweeper C:\\Users\\Username\\Documents" << std::endl;
    std::cout << "  void-sweeper -e C:\\Users\\Username\\Downloads" << std::endl;
    std::cout << "  void-sweeper -g \".tmp\" -g \".log\" C:\\Users\\Username\\Temp" << std::endl;
}

int main(int argc, char* argv[]) {
    VoidSweeper sweeper;
    std::string targetDirectory;
    
    // 解析命令行参数
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            showHelp();
            return 0;
        } else if (arg == "-e" || arg == "--execute") {
            sweeper.setDryRun(false);
        } else if (arg == "-g" || arg == "--garbage") {
            if (i + 1 < argc) {
                sweeper.addGarbageFile(argv[i + 1]);
                i++;
            } else {
                std::cerr << "错误：选项 -g 需要指定垃圾文件名！" << std::endl;
                return 1;
            }
        } else if (arg == "-b" || arg == "--blacklist") {
            if (i + 1 < argc) {
                sweeper.addBlacklistDirectory(argv[i + 1]);
                i++;
            } else {
                std::cerr << "错误：选项 -b 需要指定黑名单目录名！" << std::endl;
                return 1;
            }
        } else if (targetDirectory.empty()) {
            targetDirectory = arg;
        } else {
            std::cerr << "错误：无效的参数 \".\"！" << std::endl;
            showHelp();
            return 1;
        }
    }
    
    // 检查是否指定了目标目录
    if (targetDirectory.empty()) {
        std::cerr << "错误：请指定要扫描的目录！" << std::endl;
        showHelp();
        return 1;
    }
    
    // 设置扫描根目录
    if (!sweeper.setRootDirectory(targetDirectory)) {
        return 1;
    }
    
    // 如果不是预演模式，需要用户确认
    if (!sweeper.isDryRun()) {
        std::cout << "警告：即将执行实际删除操作！" << std::endl;
        std::cout << "请确认是否继续？(y/N)：";
        
        char confirm;
        std::cin >> confirm;
        
        if (confirm != 'y' && confirm != 'Y') {
            std::cout << "操作已取消。" << std::endl;
            return 0;
        }
    }
    
    // 启动清理过程
    sweeper.startCleanup();
    
    return 0;
}
