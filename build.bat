@echo off
echo Void Sweeper 编译脚本
echo ====================

:: 检查是否安装了 Visual Studio
try (
    call "%VS160COMNTOOLS%\..\..\VC\Auxiliary\Build\vcvarsall.bat" x64
) catch (
    echo 错误: 未找到 Visual Studio 2019 或更高版本
    echo 请安装 Visual Studio 并确保选择了 C++ 开发工具
    pause
    exit /b 1
)

:: 创建构建目录
if not exist build mkdir build
cd build

:: 运行 CMake 和编译
echo 正在配置 CMake...
cmake .. -G "Visual Studio 16 2019" -A x64
if errorlevel 1 (
    echo CMake 配置失败
    pause
    exit /b 1
)

echo 正在编译...
cmake --build . --config Release
if errorlevel 1 (
    echo 编译失败
    pause
    exit /b 1
)

echo 编译成功！
echo 可执行文件位于 build\Release\void_sweeper.exe
pause
