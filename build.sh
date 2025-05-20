#!/bin/bash

# 检查是否安装了必要的工具
command -v cmake >/dev/null 2>&1 || { echo "需要安装CMake"; exit 1; }
command -v ninja >/dev/null 2>&1 || { echo "需要安装Ninja"; exit 1; }

# 创建构建目录
mkdir -p build
cd build

# 配置项目
cmake -G Ninja ..

# 构建项目
ninja

# 检查构建是否成功
if [ $? -eq 0 ]; then
    echo "构建成功！"
    echo "可执行文件位于: $(pwd)/bin/WarehouseSimulation"
else
    echo "构建失败！"
    exit 1
fi 