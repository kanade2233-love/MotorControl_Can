#!/bin/bash

echo "=== CAN Viewer 电机控制版本构建脚本 ==="

# 检查Qt环境
echo "1. 检查Qt环境..."
if ! pkg-config --exists Qt5Core Qt5Widgets Qt5Gui; then
    echo "错误: Qt5开发包未安装"
    echo "请运行: sudo apt-get install qtbase5-dev"
    exit 1
fi

echo "Qt5环境检查通过"

# 检查库文件
echo -e "\n2. 检查库文件..."
if [ ! -f "libcontrolcan.so" ]; then
    echo "错误: libcontrolcan.so 不存在"
    exit 1
fi

echo "库文件检查通过"

# 清理旧文件
echo -e "\n3. 清理旧文件..."
make clean 2>/dev/null || true
rm -f *.o main

# 编译项目
echo -e "\n4. 编译项目..."
make -f Makefile.new 2>&1 | tee build.log

if [ $? -eq 0 ]; then
    echo -e "\n编译成功！"
    echo "可执行文件: ./main"
    echo -e "\n5. 运行程序..."
    echo "设置环境变量..."
    export XDG_RUNTIME_DIR=/tmp/runtime-root
    export QT_QPA_PLATFORM=xcb
    
    echo "启动CAN Viewer..."
    ./main
else
    echo -e "\n编译失败，请检查 build.log"
    exit 1
fi





