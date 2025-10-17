#!/bin/bash

echo "=== CAN设备详细调试脚本 ==="

echo "1. 检查USB设备连接..."
lsusb | grep -i can
lsusb | grep -i usb

echo -e "\n2. 检查设备文件..."
ls -la /dev/ttyUSB* 2>/dev/null || echo "未找到USB串口设备"
ls -la /dev/usb* 2>/dev/null || echo "未找到USB设备"
ls -la /dev/can* 2>/dev/null || echo "未找到CAN设备"

echo -e "\n3. 检查进程..."
ps aux | grep -i can
ps aux | grep -i main

echo -e "\n4. 检查库文件..."
ls -la libcontrolcan.so
ldd libcontrolcan.so

echo -e "\n5. 检查环境变量..."
echo "XDG_RUNTIME_DIR: $XDG_RUNTIME_DIR"
echo "DISPLAY: $DISPLAY"
echo "QT_QPA_PLATFORM: $QT_QPA_PLATFORM"

echo -e "\n6. 设置环境变量..."
export XDG_RUNTIME_DIR=/tmp/runtime-root
export QT_QPA_PLATFORM=xcb
echo "环境变量已设置"

echo -e "\n7. 编译程序..."
cd /home/wheeltec/controlcan1/controlcan
make clean
make 2>&1 | tee build.log

if [ $? -eq 0 ]; then
    echo "编译成功"
    echo -e "\n8. 运行程序并捕获输出..."
    timeout 10s ./main 2>&1 | tee run.log
    echo -e "\n程序运行完成，检查日志文件 run.log"
else
    echo "编译失败，检查 build.log"
fi

echo -e "\n9. 检查系统日志..."
dmesg | tail -20 | grep -i usb
dmesg | tail -20 | grep -i can

echo -e "\n调试完成"





