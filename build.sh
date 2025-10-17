#!/bin/bash

# CAN Viewer 构建脚本
# 适用于 Ubuntu 22.04.5 LTS (aarch64) 环境

echo "=== CAN Viewer 构建脚本 ==="
echo "目标平台: Ubuntu 22.04.5 LTS (aarch64)"
echo "Qt版本: 5.15.3"
echo "编译器: GCC/G++ 11.4"
echo ""

# 检查依赖
echo "检查依赖..."
if ! command -v qmake &> /dev/null; then
    echo "错误: 未找到 qmake，请安装 Qt5 开发包"
    echo "运行: sudo apt install qt5-default qtbase5-dev"
    exit 1
fi

if ! command -v cmake &> /dev/null; then
    echo "错误: 未找到 cmake"
    echo "运行: sudo apt install cmake"
    exit 1
fi

if [ ! -f "libcontrolcan.so" ]; then
    echo "错误: 未找到 libcontrolcan.so"
    echo "请确保 libcontrolcan.so 文件在当前目录"
    exit 1
fi

if [ ! -f "controlcan.h" ]; then
    echo "错误: 未找到 controlcan.h"
    echo "请确保 controlcan.h 文件在当前目录"
    exit 1
fi

echo "依赖检查通过"
echo ""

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
    exit 1
fi

# 编译项目
echo "编译项目..."
make -j$(nproc)

if [ $? -ne 0 ]; then
    echo "错误: 编译失败"
    exit 1
fi

echo ""
echo "=== 构建完成 ==="
echo "可执行文件位置: build/bin/CANViewer"
echo ""
echo "运行程序:"
echo "  cd build/bin"
echo "  ./CANViewer"
echo ""
echo "或者直接运行:"
echo "  ./build/bin/CANViewer"
