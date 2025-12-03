# Void Sweeper - 智能空文件夹清理工具

一个基于 C++17 的智能空文件夹清理工具，能够递归识别并删除嵌套的空目录以及仅包含特定垃圾文件的伪空目录。

## 功能特性

### 🔍 智能识别
- **空目录清理**: 自动识别并删除多层嵌套的空文件夹
- **伪空目录处理**: 识别仅包含垃圾文件的目录，先清理垃圾文件再删除目录
- **垃圾文件过滤**: 支持自定义垃圾文件模式（如 Thumbs.db, *.tmp, .DS_Store 等）

### 🛡️ 安全保护
- **预演模式**: 默认启动，仅显示操作预览而不实际删除
- **根目录保护**: 禁止扫描磁盘根目录，防止灾难性误操作
- **受保护目录**: 内置系统重要目录保护机制，支持自定义保护列表
- **用户确认**: 实际删除前需要用户明确确认

### 📊 详细统计
- 扫描目录总数
- 成功删除的目录和文件数量
- 跳过的受保护目录和非空目录数量
- 删除失败的数量统计

### 🛠️ 灵活配置
- 支持命令行参数配置
- 可自定义垃圾文件模式
- 可添加自定义受保护目录
- 支持 Windows 和 Unix-like 系统

## 编译安装

### 依赖
- C++17 编译器（GCC 7+, Clang 6+, MSVC 2017+）
- CMake 3.16+

### 编译步骤

```bash
# 创建构建目录
mkdir build
cd build

# 配置 CMake
cmake ..

# 编译
cmake --build .

# 安装（可选）
sudo cmake --install .
```

## 使用方法

### 基本用法

```bash
# 预演模式（默认）- 仅显示操作预览
void_sweeper /path/to/directory

# 实际删除模式 - 需要确认
void_sweeper -f /path/to/directory

# 自动确认删除
void_sweeper -y -f /path/to/directory
```

### 命令行选项

```
-h, --help          显示帮助信息
-y, --yes           自动确认执行删除操作
-n, --dry-run       仅预演操作，不实际删除（默认）
-f, --force         实际执行删除操作
--no-garbage        不删除垃圾文件
--garbage <模式>    添加自定义垃圾文件模式（可多次使用）
--protected <名称>  添加受保护目录名称（可多次使用）
```

### 示例

```bash
# 预演清理 Documents 目录
void_sweeper ~/Documents

# 实际清理 Downloads 目录
void_sweeper -f ~/Downloads

# 添加自定义垃圾文件模式
void_sweeper --garbage *.log --garbage *.tmp /path/to/clean

# 添加自定义受保护目录
void_sweeper --protected MyImportantDir --protected Backup /path/to/clean
```

## 默认配置

### 默认垃圾文件模式

- Thumbs.db
- desktop.ini
- .DS_Store
- *.tmp, *.temp
- *.swp
- __pycache__
- *.pyc, *.pyo
- *.log
- *.bak, *.old, *.backup

### 默认受保护目录

- System Volume Information
- $Recycle.Bin
- Program Files, Program Files (x86)
- Windows, WinNT
- System, Boot, Recovery
- OneDrive, AppData
- Local Settings, Documents and Settings

## 工作原理

1. **后序遍历**: 采用自底向上的递归算法，先处理最深层的子目录
2. **垃圾文件清理**: 自动识别并清理目录中的垃圾文件
3. **空目录检查**: 检查目录是否为空，空则删除
4. **回溯处理**: 子目录删除后回溯检查父目录是否变为空

## 安全注意事项

1. **预演模式**: 始终建议先使用预演模式查看操作预览
2. **重要数据**: 在清理包含重要数据的目录前请谨慎确认
3. **权限问题**: 确保程序有足够的文件系统访问权限
4. **系统目录**: 避免在系统目录上运行，可能导致系统问题

## 许可证

MIT License

## 贡献

欢迎提交 Issue 和 Pull Request！