#!/bin/bash

echo "=== CAN设备调试脚本 ==="
echo "1. 检查USB设备连接..."
lsusb | grep -i can

echo -e "\n2. 检查设备文件..."
ls -la /dev/ttyUSB* 2>/dev/null || echo "未找到USB串口设备"
ls -la /dev/usb* 2>/dev/null || echo "未找到USB设备"

echo -e "\n3. 检查进程..."
ps aux | grep -i can

echo -e "\n4. 检查库文件..."
ls -la libcontrolcan.so

echo -e "\n5. 设置环境变量..."
export XDG_RUNTIME_DIR=/tmp/runtime-root
echo "XDG_RUNTIME_DIR设置为: $XDG_RUNTIME_DIR"

echo -e "\n6. 编译并运行程序..."
cd /home/wheeltec/controlcan1/controlcan
make clean
make
if [ $? -eq 0 ]; then
    echo "编译成功，运行程序..."
    ./main
else
    echo "编译失败"
fi





