#ifndef VOID_SWEEPER_HPP
#define VOID_SWEEPER_HPP

#include <string>
#include <vector>
#include <filesystem>
#include <functional>
#include <optional>

namespace fs = std::filesystem;

namespace void_sweeper {

// 清理结果统计
struct Statistics {
    size_t total_scanned = 0;          // 扫描的目录总数
    size_t deleted_directories = 0;    // 成功删除的目录数
    size_t deleted_files = 0;          // 成功删除的文件数
    size_t skipped_protected = 0;      // 跳过的受保护目录数
    size_t skipped_non_empty = 0;      // 跳过的非空目录数
    size_t deletion_errors = 0;        // 删除失败的数量
};

// 清理选项
struct CleanupOptions {
    bool dry_run = true;               // 预演模式（默认开启）
    bool delete_garbage_files = true;  // 是否删除垃圾文件
    std::vector<std::string> garbage_patterns;  // 垃圾文件模式
    std::vector<std::string> protected_dirs;    // 受保护目录名称
};

// 清理结果回调
using ProgressCallback = std::function<void(const fs::path& path, const std::string& action)>;

class VoidSweeper {
private:
    CleanupOptions options_;
    Statistics stats_;
    ProgressCallback callback_;

    // 检查目录是否受保护
    bool is_protected(const fs::path& dir) const;

    // 检查文件是否为垃圾文件
    bool is_garbage_file(const fs::path& file) const;

    // 清理目录中的垃圾文件
    bool cleanup_garbage_files(const fs::path& dir);

    // 递归清理目录（后序遍历）
    bool clean_directory_recursive(const fs::path& dir);

public:
    VoidSweeper(CleanupOptions options = {}, ProgressCallback callback = nullptr)
        : options_(std::move(options)), callback_(std::move(callback)) {}

    // 开始清理
    bool start_cleanup(const fs::path& root_dir);

    // 获取统计信息
    const Statistics& get_statistics() const { return stats_; }

    // 重置统计信息
    void reset_statistics() { stats_ = Statistics{}; }

    // 获取默认配置
    static CleanupOptions get_default_options();
};

// 工具函数
namespace utils {
    // 检查路径是否为根目录
    bool is_root_directory(const fs::path& path);

    // 获取用户确认
    bool get_user_confirmation(const std::string& prompt);

    // 打印统计信息
    void print_statistics(const Statistics& stats);

    // 打印帮助信息
    void print_help();
}

} // namespace void_sweeper

#endif // VOID_SWEEPER_HPP
