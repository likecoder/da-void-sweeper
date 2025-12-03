@echo off
setlocal enabledelayedexpansion

REM Build script for Void Sweeper

REM Set variables
set PROJECT_NAME=VoidSweeper
set BUILD_DIR=build
set CMAKE_ARGS=-DCMAKE_BUILD_TYPE=Release

REM Check if CMake is available
cmake --version >nul 2>&1
if errorlevel 1 (
    echo Error: CMake not found. Please install CMake 3.15 or higher first.
    echo Download: https://cmake.org/download/
    pause
    exit /b 1
)

REM Create build directory
if not exist "%BUILD_DIR%" (
    echo Creating build directory: %BUILD_DIR%
    mkdir "%BUILD_DIR%"
)

REM Enter build directory
cd "%BUILD_DIR%"

REM Configure CMake
echo Configuring CMake...
cmake .. %CMAKE_ARGS%
if errorlevel 1 (
    echo Error: CMake configuration failed
    pause
    exit /b 1
)

REM Build project
echo Building project...
cmake --build . --config Release
if errorlevel 1 (
    echo Error: Project build failed
    pause
    exit /b 1
)

echo.
echo Build successful!
echo Executable location: %BUILD_DIR%\Release\void-sweeper.exe
echo.
pause
endlocal