@echo off
setlocal enabledelayedexpansion

:: 检查是否安装了必要的工具
where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo 需要安装CMake
    exit /b 1
)

where ninja >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo 需要安装Ninja
    exit /b 1
)

:: 创建构建目录
if not exist build mkdir build
cd build

:: 配置项目
cmake -G Ninja ..

:: 构建项目
ninja

:: 检查构建是否成功
if %ERRORLEVEL% equ 0 (
    echo 构建成功！
    echo 可执行文件位于: %CD%\bin\WarehouseSimulation.exe
) else (
    echo 构建失败！
    exit /b 1
) 