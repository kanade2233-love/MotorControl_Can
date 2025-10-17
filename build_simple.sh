#!/bin/bash

# 简化的构建脚本 - 用于测试编译

echo "=== CAN Viewer 简化构建测试 ==="

# 检查基本文件
echo "检查源文件..."
required_files=("main.cpp" "mainwindow.h" "mainwindow.cpp" "canthread.h" "canthread.cpp" "canmodel.h" "canmodel.cpp" "controlcan.h" "libcontrolcan.so")

for file in "${required_files[@]}"; do
    if [ ! -f "$file" ]; then
        echo "错误: 缺少文件 $file"
        exit 1
    fi
done

echo "所有源文件检查通过"

# 创建构建目录
echo "创建构建目录..."
if [ -d "build" ]; then
    echo "清理旧的构建目录..."
    rm -rf build
fi

mkdir build
cd build

# 配置项目
echo "配置项目..."
cmake .. -DCMAKE_BUILD_TYPE=Release

if [ $? -ne 0 ]; then
    echo "错误: CMake 配置失败"
    echo "请检查Qt5是否正确安装"
    exit 1
fi

echo "CMake配置成功"

# 编译项目
echo "开始编译..."
make -j$(nproc)

if [ $? -ne 0 ]; then
    echo "错误: 编译失败"
    echo "请检查代码语法和依赖"
    exit 1
fi

echo ""
echo "=== 编译成功 ==="
echo "可执行文件: build/bin/CANViewer"
echo ""
echo "运行程序:"
echo "  ./bin/CANViewer"
