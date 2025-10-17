#!/bin/bash

# Ubuntu ARM64 依赖安装脚本
# 适用于 Ubuntu 22.04.5 LTS (aarch64) 环境

echo "=== Ubuntu ARM64 依赖安装脚本 ==="
echo "目标平台: Ubuntu 22.04.5 LTS (aarch64)"
echo ""

# 更新包列表
echo "1. 更新包列表..."
sudo apt update
echo ""

# 安装基础构建工具
echo "2. 安装基础构建工具..."
sudo apt install -y build-essential
echo ""

# 安装CMake
echo "3. 安装CMake..."
sudo apt install -y cmake
echo ""

# 安装Qt5开发包
echo "4. 安装Qt5开发包..."
sudo apt install -y qt5-default qtbase5-dev
echo ""

# 安装额外的Qt5组件（可选）
echo "5. 安装额外的Qt5组件..."
sudo apt install -y qtbase5-dev-tools qtchooser qt5-qmake qtbase5-dev-tools
echo ""

# 验证安装
echo "6. 验证安装..."
echo "qmake版本:"
qmake --version
echo ""

echo "CMake版本:"
cmake --version
echo ""

echo "GCC版本:"
gcc --version | head -1
echo ""

echo "G++版本:"
g++ --version | head -1
echo ""

echo "Qt5库版本:"
pkg-config --modversion Qt5Core Qt5Widgets
echo ""

echo "=== 安装完成 ==="
echo "所有依赖已安装完成，可以开始构建项目"
echo ""
echo "运行环境检查:"
echo "  chmod +x check_env.sh"
echo "  ./check_env.sh"
echo ""
echo "构建项目:"
echo "  chmod +x build_simple.sh"
echo "  ./build_simple.sh"
