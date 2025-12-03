# 智能空文件夹清理工具 (Void Sweeper)

一个基于C++17标准开发的智能空文件夹清理工具，采用递归算法深度遍历文件系统，能够识别并删除嵌套的空目录以及仅包含特定垃圾文件的伪空目录，同时严格遵循安全优先原则提供预演模式。

## 功能特性

### 1. 递归后序遍历清理
- 采用自底向上的后序遍历算法
- 先处理最深层的子目录，再回溯判断父目录
- 一次性清除多层嵌套的空文件夹结构

### 2. 伪空目录智能识别
- 内置常见垃圾文件列表（Thumbs.db、.DS_Store、desktop.ini等）
- 支持用户自定义垃圾文件列表
- 自动清理目录中的垃圾文件，然后删除变为空的目录

### 3. 安全保护机制
- **预演模式**：默认启动，仅显示操作计划不执行实际删除
- **根目录保护**：禁止扫描磁盘根目录，防止灾难性误操作
- **保护目录列表**：内置系统关键目录保护（Windows、Program Files等）
- **用户确认**：执行模式下需要用户输入"YES"确认操作

### 4. 异常处理与统计
- 捕获权限不足、文件被占用等异常
- 输出详细的错误信息，不中断主程序流程
- 提供扫描目录总数、成功删除数量、失败次数等统计数据

## 技术实现

- **开发语言**：C++17
- **文件系统操作**：使用C++17标准filesystem库
- **构建系统**：CMake 3.15+
- **跨平台支持**：Windows、Linux、macOS

## 快速开始

### 构建项目

```bash
# 创建构建目录
mkdir build
cd build

# 配置CMake
cmake ..

# 编译项目
cmake --build . --config Release
```

### 使用方法

#### 基本用法

```bash
# 预演模式（默认）：显示将删除的目录但不执行
void-sweeper C:\Temp

# 执行模式：实际删除目录（需要确认）
void-sweeper -e C:\Temp
```

#### 命令行选项

```
用法: void-sweeper [选项] <目录路径>

选项:
  -h, --help     显示帮助信息
  -e, --execute  执行实际删除操作（默认仅预演）
  -r, --recursive 递归扫描子目录（默认启用）
  -i, --ignore <文件> 添加垃圾文件到忽略列表
  -p, --protect <目录> 添加目录到保护列表
```

#### 示例

```bash
# 预演清理C:\Temp目录
void-sweeper C:\Temp

# 执行清理C:\Temp目录
void-sweeper -e C:\Temp

# 添加test.log到垃圾文件列表
void-sweeper -i test.log C:\Temp

# 添加backup目录到保护列表
void-sweeper -p backup C:\Temp
```

## 默认配置

### 默认垃圾文件列表

- thumbs.db
- .ds_store
- desktop.ini
- $recycle.bin
- system volume information
- temp
- tmp

### 默认保护目录列表

- windows
- program files
- program files (x86)
- programdata
- users
- appdata
- local settings
- my documents
- my pictures
- my music
- my videos

## 项目结构

```
void-sweeper/
├─ build/                # 构建输出目录
├─ src/                  # 源代码
│  └─ main.cpp          # 主程序文件
├─ tests/               # 测试代码
│  ├─ test_void_sweeper.cpp  # 测试程序
│  └─ CMakeLists.txt    # 测试CMake配置
├─ CMakeLists.txt       # 主CMake配置
└─ README.md            # 项目说明文档
```

## 测试

```bash
# 运行测试
cd build
ctest
```

## 注意事项

1. **安全第一**：始终先使用预演模式查看操作计划
2. **谨慎操作**：执行模式会永久删除文件和目录，请谨慎使用
3. **权限问题**：确保程序有足够的权限访问目标目录
4. **系统目录**：不要尝试扫描系统关键目录（如C:\Windows）

## 许可证

MIT License

## 贡献

欢迎提交Issue和Pull Request来改进这个项目。