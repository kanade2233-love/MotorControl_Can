# CAN Viewer - Qt可视化CAN数据监控工具

基于Qt5开发的CAN总线数据监控和发送工具，支持USB-CAN设备的数据收发和实时监控。

## 环境要求

- **操作系统**: Ubuntu 22.04.5 LTS (aarch64)
- **架构**: ARM64 (aarch64) - 适用于NVIDIA Jetson设备
- **Qt版本**: Qt 5.15.3（系统自带）
- **编译器**: GCC/G++ 11.4
- **构建工具**: CMake 3.22.1, make

## 功能特性

### 核心功能
- ✅ **实时数据接收**: 支持CAN1/CAN2双通道数据接收
- ✅ **数据发送**: 手动输入ID和数据发送CAN帧
- ✅ **数据滤波**: 支持按ID过滤接收数据
- ✅ **多波特率支持**: 125K/250K/500K/1M波特率
- ✅ **实时统计**: 接收/发送/错误计数统计
- ✅ **设备管理**: 自动检测和连接USB-CAN设备

### 界面特性
- 🎨 **现代化界面**: 基于Qt5 Fusion样式的深色主题
- 📊 **数据表格**: 实时显示CAN数据帧信息
- 📝 **日志系统**: 详细的操作日志记录
- 🔄 **自动滚动**: 可选择自动滚动到最新数据
- 📈 **统计图表**: 实时显示数据接收率

## 项目结构

```
controlcan/
├── CMakeLists.txt          # CMake构建配置
├── build.sh               # 构建脚本
├── controlcan.h           # CAN库头文件
├── libcontrolcan.so       # CAN库动态链接库
├── main.cpp               # 主程序入口
├── mainwindow.h/.cpp      # 主窗口类
├── canthread.h/.cpp       # CAN通信线程
├── canmodel.h/.cpp        # CAN数据模型
└── README.md              # 说明文档
```

## 快速开始

### 1. 环境检查

```bash
# 运行环境检查脚本
chmod +x check_env.sh
./check_env.sh
```

### 2. 安装依赖

如果环境检查发现缺少依赖，运行安装脚本：

```bash
# 安装所有必需依赖
chmod +x install_deps.sh
./install_deps.sh
```

或者手动安装：

```bash
# 更新包列表
sudo apt update

# 安装基础构建工具
sudo apt install build-essential

# 安装CMake
sudo apt install cmake

# 安装Qt5开发包
sudo apt install qt5-default qtbase5-dev
```

### 3. 构建项目

```bash
# 使用简化构建脚本（推荐）
chmod +x build_simple.sh
./build_simple.sh

# 或使用完整构建脚本
chmod +x build.sh
./build.sh

# 或手动构建
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### 4. 运行程序

```bash
# 运行程序
./build/bin/CANViewer
```

## 使用说明

### 设备连接
1. 确保USB-CAN设备已正确连接
2. 点击"连接设备"按钮
3. 选择CAN通道（CAN1/CAN2）
4. 选择波特率（默认125K）
5. 设备连接成功后状态显示为"已连接"

### 数据接收
- 程序会自动接收CAN总线上的数据
- 数据实时显示在表格中，包含：
  - 时间戳
  - 通道（CAN1/CAN2）
  - 方向（RX/TX）
  - ID（十六进制）
  - 数据长度
  - 数据内容
  - 帧类型（标准/扩展/远程）

### 数据发送
1. 在"数据发送"区域输入：
   - ID（十六进制，如：123）
   - 数据（十六进制，空格分隔，如：01 02 03 04）
2. 点击"发送"按钮
3. 可选择"循环发送"进行重复发送

### 数据滤波
1. 勾选"启用滤波"
2. 输入要过滤的ID（十六进制）
3. 点击"应用滤波"
4. 只有匹配ID的数据才会显示

### 统计信息
- **接收**: 显示接收到的数据帧总数
- **发送**: 显示发送的数据帧总数
- **错误**: 显示通信错误次数
- **接收率**: 显示每秒接收帧数

## 技术实现

### 架构设计
- **主线程**: UI界面和用户交互
- **CAN线程**: 独立的CAN数据收发线程
- **数据模型**: MVC模式的数据管理
- **信号槽**: Qt信号槽机制实现线程间通信

### 关键类说明
- `MainWindow`: 主窗口界面，负责UI交互
- `CANThread`: CAN通信线程，处理设备操作和数据收发
- `CANModel`: 数据模型，管理CAN数据的存储和显示
- `CANData`: 数据结构，封装CAN帧信息

### 线程安全
- 使用QMutex保护共享数据
- 通过信号槽实现线程间安全通信
- 避免UI线程阻塞，保证界面响应性

## 故障排除

### 常见问题

**Q: 编译时提示找不到Qt5**
```bash
sudo apt install qt5-default qtbase5-dev
```

**Q: 运行时提示找不到libcontrolcan.so**
```bash
# 确保库文件在正确位置
ls -la libcontrolcan.so
# 如果库文件在其他位置，创建软链接
ln -s /path/to/libcontrolcan.so ./libcontrolcan.so
```

**Q: 设备连接失败**
- 检查USB-CAN设备是否正确连接
- 确认设备驱动已正确安装
- 检查设备权限（可能需要sudo运行）

**Q: 无法接收数据**
- 确认CAN总线有数据活动
- 检查波特率设置是否匹配
- 确认CAN设备工作正常

### 调试模式
```bash
# 使用调试模式编译
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)

# 运行调试版本
./bin/CANViewer
```

## 开发说明

### 扩展功能
- 数据导出功能（CSV格式）
- 数据回放功能
- 更多滤波选项
- 数据图表显示
- 多设备支持

### 代码贡献
1. Fork项目
2. 创建功能分支
3. 提交更改
4. 创建Pull Request

## 许可证

本项目基于原始CAN库开发，请遵循相应的许可证要求。

## 联系方式

如有问题或建议，请通过以下方式联系：
- 项目Issues
- 技术讨论群

---

**注意**: 本工具专为Ubuntu 22.04.5 LTS (aarch64)环境设计，在其他平台上可能需要调整编译配置。
