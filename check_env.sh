#!/bin/bash

# Ubuntu ARM64 环境检查脚本
# 适用于 Ubuntu 22.04.5 LTS (aarch64) 环境

echo "=== Ubuntu ARM64 环境检查 ==="
echo "目标平台: Ubuntu 22.04.5 LTS (aarch64)"
echo ""

# 检查系统信息
echo "1. 系统信息检查..."
echo "操作系统: $(lsb_release -d | cut -f2)"
echo "内核版本: $(uname -r)"
echo "架构: $(uname -m)"
echo ""

# 检查Qt5
echo "2. Qt5 环境检查..."
if command -v qmake &> /dev/null; then
    echo "✓ qmake 已安装: $(qmake --version | head -1)"
else
    echo "✗ qmake 未安装"
    echo "  安装命令: sudo apt install qt5-default qtbase5-dev"
fi

if command -v qmake-qt5 &> /dev/null; then
    echo "✓ qmake-qt5 已安装: $(qmake-qt5 --version | head -1)"
fi

# 检查Qt5库
if pkg-config --exists Qt5Core Qt5Widgets; then
    echo "✓ Qt5 开发库已安装"
    echo "  Qt5Core版本: $(pkg-config --modversion Qt5Core)"
    echo "  Qt5Widgets版本: $(pkg-config --modversion Qt5Widgets)"
else
    echo "✗ Qt5 开发库未安装"
    echo "  安装命令: sudo apt install qtbase5-dev"
fi
echo ""

# 检查CMake
echo "3. CMake 环境检查..."
if command -v cmake &> /dev/null; then
    echo "✓ CMake 已安装: $(cmake --version | head -1)"
else
    echo "✗ CMake 未安装"
    echo "  安装命令: sudo apt install cmake"
fi
echo ""

# 检查编译器
echo "4. 编译器环境检查..."
if command -v gcc &> /dev/null; then
    echo "✓ GCC 已安装: $(gcc --version | head -1)"
else
    echo "✗ GCC 未安装"
    echo "  安装命令: sudo apt install build-essential"
fi

if command -v g++ &> /dev/null; then
    echo "✓ G++ 已安装: $(g++ --version | head -1)"
else
    echo "✗ G++ 未安装"
    echo "  安装命令: sudo apt install build-essential"
fi
echo ""

# 检查构建工具
echo "5. 构建工具检查..."
if command -v make &> /dev/null; then
    echo "✓ make 已安装: $(make --version | head -1)"
else
    echo "✗ make 未安装"
    echo "  安装命令: sudo apt install build-essential"
fi
echo ""

# 检查项目文件
echo "6. 项目文件检查..."
required_files=("main.cpp" "mainwindow.h" "mainwindow.cpp" "canthread.h" "canthread.cpp" "canmodel.h" "canmodel.cpp" "controlcan.h" "libcontrolcan.so" "CMakeLists.txt")

all_files_exist=true
for file in "${required_files[@]}"; do
    if [ -f "$file" ]; then
        echo "✓ $file"
    else
        echo "✗ $file (缺失)"
        all_files_exist=false
    fi
done

if [ "$all_files_exist" = true ]; then
    echo ""
    echo "=== 环境检查完成 ==="
    echo "✓ 所有必需文件都存在"
    echo ""
    echo "可以开始构建项目:"
    echo "  chmod +x build_simple.sh"
    echo "  ./build_simple.sh"
else
    echo ""
    echo "=== 环境检查完成 ==="
    echo "✗ 缺少必需文件，请检查项目完整性"
fi
