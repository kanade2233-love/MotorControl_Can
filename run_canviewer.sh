#!/bin/bash

echo "=== CAN Viewer 电机控制版本启动脚本 ==="

# 设置环境变量
export XDG_RUNTIME_DIR=/tmp/runtime-root
export DISPLAY=:0
export QT_QPA_PLATFORM=xcb

echo "环境变量设置:"
echo "XDG_RUNTIME_DIR: $XDG_RUNTIME_DIR"
echo "DISPLAY: $DISPLAY"
echo "QT_QPA_PLATFORM: $QT_QPA_PLATFORM"

# 检查程序是否存在
if [ ! -f "./build_debug/bin/CANViewer" ]; then
    echo "错误: 找不到可执行文件 ./build_debug/bin/CANViewer"
    echo "请先编译程序: make -C build_debug"
    exit 1
fi

echo -e "\n启动CAN Viewer..."
./build_debug/bin/CANViewer




