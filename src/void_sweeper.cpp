#include "void_sweeper.hpp"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace void_sweeper {

using namespace std;

// 默认垃圾文件模式
const vector<string> DEFAULT_GARBAGE_PATTERNS = {
    "Thumbs.db",
    "Thumbs.db:encryptable",
    "desktop.ini",
    "*.tmp",
    "*.temp",
    "*.swp",
    ".DS_Store",
    "__pycache__",
    "*.pyc",
    "*.pyo",
    "*.log",
    "*.bak",
    "*.old",
    "*.backup"
};

// 默认受保护目录
const vector<string> DEFAULT_PROTECTED_DIRS = {
    "System Volume Information",
    "$Recycle.Bin",
    "Program Files",
    "Program Files (x86)",
    "Windows",
    "WinNT",
    "System",
    "Boot",
    "Recovery",
    "OneDrive",
    "AppData",
    "Local Settings",
    "Documents and Settings"
};

bool VoidSweeper::is_protected(const fs::path& dir) const {
    if (!dir.has_filename()) {
        return false;
    }

    string dir_name = dir.filename().string();
    transform(dir_name.begin(), dir_name.end(), dir_name.begin(), ::tolower);

    for (const auto& protected_dir : options_.protected_dirs) {
        string protected_name = protected_dir;
        transform(protected_name.begin(), protected_name.end(), protected_name.begin(), ::tolower);
        if (dir_name == protected_name) {
            return true;
        }
    }

    return false;
}

bool VoidSweeper::is_garbage_file(const fs::path& file) const {
    if (!file.has_filename()) {
        return false;
    }

    string file_name = file.filename().string();
    transform(file_name.begin(), file_name.end(), file_name.begin(), ::tolower);

    for (const auto& pattern : options_.garbage_patterns) {
        string lower_pattern = pattern;
        transform(lower_pattern.begin(), lower_pattern.end(), lower_pattern.begin(), ::tolower);

        if (lower_pattern == file_name) {
            return true;
        }

        if (lower_pattern.size() > 1 && lower_pattern[0] == '*') {
            string extension = lower_pattern.substr(1);
            if (file_name.size() >= extension.size() && 
                file_name.substr(file_name.size() - extension.size()) == extension) {
                return true;
            }
        }
    }

    return false;
}

bool VoidSweeper::cleanup_garbage_files(const fs::path& dir) {
    if (!fs::is_directory(dir)) {
        return false;
    }

    bool cleaned_any = false;

    try {
        for (const auto& entry : fs::directory_iterator(dir)) {
            if (entry.is_regular_file() || entry.is_symlink()) {
                if (is_garbage_file(entry.path())) {
                    if (callback_) {
                        callback_(entry.path(), "将删除垃圾文件");
                    }

                    if (!options_.dry_run) {
                        try {
                            fs::remove(entry.path());
                            stats_.deleted_files++;
                            cleaned_any = true;
                        } catch (const fs::filesystem_error& e) {
                            if (callback_) {
                                callback_(entry.path(), "删除失败: " + string(e.what()));
                            }
                            stats_.deletion_errors++;
                        }
                    } else {
                        cleaned_any = true;
                    }
                }
            }
        }
    } catch (const fs::filesystem_error& e) {
        if (callback_) {
            callback_(dir, "访问目录失败: " + string(e.what()));
        }
        stats_.deletion_errors++;
        return false;
    }

    return cleaned_any;
}

bool VoidSweeper::clean_directory_recursive(const fs::path& dir) {
    stats_.total_scanned++;

    if (is_protected(dir)) {
        if (callback_) {
            callback_(dir, "跳过受保护目录");
        }
        stats_.skipped_protected++;
        return false;
    }

    bool became_empty = false;

    try {
        // 先递归清理所有子目录（后序遍历）
        vector<fs::path> subdirs;
        for (const auto& entry : fs::directory_iterator(dir)) {
            if (entry.is_directory() && !entry.is_symlink()) {
                subdirs.push_back(entry.path());
            }
        }

        for (const auto& subdir : subdirs) {
            clean_directory_recursive(subdir);
        }

        // 清理当前目录中的垃圾文件
        if (options_.delete_garbage_files) {
            cleanup_garbage_files(dir);
        }

        // 检查目录是否为空
        bool is_empty = true;
        try {
            is_empty = fs::is_empty(dir);
        } catch (const fs::filesystem_error& e) {
            if (callback_) {
                callback_(dir, "检查目录是否为空失败: " + string(e.what()));
            }
            stats_.deletion_errors++;
            return false;
        }

        if (is_empty) {
            if (callback_) {
                callback_(dir, "将删除空目录");
            }

            if (!options_.dry_run) {
                try {
                    fs::remove(dir);
                    stats_.deleted_directories++;
                    became_empty = true;
                } catch (const fs::filesystem_error& e) {
                    if (callback_) {
                        callback_(dir, "删除目录失败: " + string(e.what()));
                    }
                    stats_.deletion_errors++;
                    became_empty = false;
                }
            } else {
                became_empty = true;
            }
        } else {
            stats_.skipped_non_empty++;
        }

    } catch (const fs::filesystem_error& e) {
        if (callback_) {
            callback_(dir, "处理目录失败: " + string(e.what()));
        }
        stats_.deletion_errors++;
        return false;
    }

    return became_empty;
}

bool VoidSweeper::start_cleanup(const fs::path& root_dir) {
    if (!fs::exists(root_dir)) {
        throw invalid_argument("路径不存在: " + root_dir.string());
    }

    if (!fs::is_directory(root_dir)) {
        throw invalid_argument("不是目录: " + root_dir.string());
    }

    if (utils::is_root_directory(root_dir)) {
        throw invalid_argument("禁止扫描根目录以防止误操作");
    }

    reset_statistics();

    if (callback_) {
        callback_(root_dir, "开始扫描目录");
    }

    return clean_directory_recursive(root_dir);
}

CleanupOptions VoidSweeper::get_default_options() {
    CleanupOptions options;
    options.dry_run = true;
    options.delete_garbage_files = true;
    options.garbage_patterns = DEFAULT_GARBAGE_PATTERNS;
    options.protected_dirs = DEFAULT_PROTECTED_DIRS;
    return options;
}

namespace utils {

bool is_root_directory(const fs::path& path) {
    fs::path absolute = fs::absolute(path);
    return absolute.root_path() == absolute;
}

bool get_user_confirmation(const string& prompt) {
    cout << prompt << " (y/N): ";
    string response;
    getline(cin, response);
    
    if (response.empty()) {
        return false;
    }
    
    char first = tolower(response[0]);
    return first == 'y' || first == 'yes';
}

void print_statistics(const Statistics& stats) {
    cout << "\n=== 清理完成 ===" << endl;
    cout << "扫描目录总数: " << stats.total_scanned << endl;
    cout << "成功删除目录: " << stats.deleted_directories << endl;
    cout << "成功删除文件: " << stats.deleted_files << endl;
    cout << "跳过受保护目录: " << stats.skipped_protected << endl;
    cout << "跳过非空目录: " << stats.skipped_non_empty << endl;
    cout << "删除失败数量: " << stats.deletion_errors << endl;
}

void print_help() {
    cout << "Void Sweeper - 智能空文件夹清理工具" << endl;
    cout << "用法: void_sweeper [选项] <目录路径>" << endl;
    cout << endl;
    cout << "选项:" << endl;
    cout << "  -h, --help          显示此帮助信息" << endl;
    cout << "  -y, --yes           自动确认执行删除操作" << endl;
    cout << "  -n, --dry-run       仅预演操作，不实际删除（默认）" << endl;
    cout << "  -f, --force         实际执行删除操作" << endl;
    cout << "  --no-garbage        不删除垃圾文件" << endl;
    cout << "  --garbage <模式>    添加自定义垃圾文件模式（可多次使用）" << endl;
    cout << "  --protected <名称>  添加受保护目录名称（可多次使用）" << endl;
    cout << endl;
    cout << "示例:" << endl;
    cout << "  void_sweeper -f /path/to/clean    # 实际清理指定目录" << endl;
    cout << "  void_sweeper -n /path/to/clean    # 仅预演清理操作" << endl;
    cout << "  void_sweeper --garbage *.log --garbage *.tmp /path/to/clean" << endl;
}

} // namespace utils

} // namespace void_sweeper
