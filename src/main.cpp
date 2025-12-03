#include "void_sweeper.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;
using namespace void_sweeper;

// 进度回调函数
void progress_callback(const fs::path& path, const string& action) {
    cout << "[INFO] " << action << ": " << path << endl;
}

int main(int argc, char* argv[]) {
    try {
        vector<string> args(argv + 1, argv + argc);
        
        if (args.empty()) {
            utils::print_help();
            return 1;
        }

        CleanupOptions options = VoidSweeper::get_default_options();
        string target_dir;
        bool auto_confirm = false;

        // 解析命令行参数
        for (size_t i = 0; i < args.size(); ++i) {
            string arg = args[i];
            
            if (arg == "-h" || arg == "--help") {
                utils::print_help();
                return 0;
            } else if (arg == "-y" || arg == "--yes") {
                auto_confirm = true;
            } else if (arg == "-n" || arg == "--dry-run") {
                options.dry_run = true;
            } else if (arg == "-f" || arg == "--force") {
                options.dry_run = false;
            } else if (arg == "--no-garbage") {
                options.delete_garbage_files = false;
            } else if (arg == "--garbage") {
                if (i + 1 < args.size()) {
                    options.garbage_patterns.push_back(args[++i]);
                } else {
                    cerr << "错误: --garbage 参数需要模式值" << endl;
                    return 1;
                }
            } else if (arg == "--protected") {
                if (i + 1 < args.size()) {
                    options.protected_dirs.push_back(args[++i]);
                } else {
                    cerr << "错误: --protected 参数需要目录名称" << endl;
                    return 1;
                }
            } else if (arg[0] == '-') {
                cerr << "错误: 未知选项 " << arg << endl;
                utils::print_help();
                return 1;
            } else {
                if (target_dir.empty()) {
                    target_dir = arg;
                } else {
                    cerr << "错误: 只能指定一个目标目录" << endl;
                    return 1;
                }
            }
        }

        if (target_dir.empty()) {
            cerr << "错误: 必须指定目标目录" << endl;
            utils::print_help();
            return 1;
        }

        fs::path target_path(target_dir);
        
        // 验证目标路径
        if (!fs::exists(target_path)) {
            cerr << "错误: 路径不存在: " << target_path << endl;
            return 1;
        }

        if (!fs::is_directory(target_path)) {
            cerr << "错误: 不是目录: " << target_path << endl;
            return 1;
        }

        if (utils::is_root_directory(target_path)) {
            cerr << "错误: 禁止扫描根目录以防止误操作" << endl;
            return 1;
        }

        // 显示配置信息
        cout << "=== Void Sweeper 配置信息 ===" << endl;
        cout << "目标目录: " << fs::absolute(target_path) << endl;
        cout << "操作模式: " << (options.dry_run ? "预演模式（不实际删除）" : "实际删除模式") << endl;
        cout << "删除垃圾文件: " << (options.delete_garbage_files ? "是" : "否") << endl;
        cout << endl;

        cout << "垃圾文件模式: " << endl;
        for (const auto& pattern : options.garbage_patterns) {
            cout << "  - " << pattern << endl;
        }
        cout << endl;

        cout << "受保护目录: " << endl;
        for (const auto& dir : options.protected_dirs) {
            cout << "  - " << dir << endl;
        }
        cout << endl;

        // 获取用户确认（除非自动确认）
        if (!options.dry_run && !auto_confirm) {
            cout << "警告: 这将实际删除文件和目录！" << endl;
            bool confirmed = utils::get_user_confirmation("确认要继续吗");
            if (!confirmed) {
                cout << "操作已取消" << endl;
                return 0;
            }
        }

        // 创建清理器并开始清理
        VoidSweeper sweeper(options, progress_callback);
        sweeper.start_cleanup(target_path);

        // 显示统计结果
        const Statistics& stats = sweeper.get_statistics();
        utils::print_statistics(stats);

        return 0;

    } catch (const exception& e) {
        cerr << "错误: " << e.what() << endl;
        return 1;
    } catch (...) {
        cerr << "错误: 发生未知异常" << endl;
        return 1;
    }
}
