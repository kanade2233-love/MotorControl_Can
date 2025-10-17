cmake_minimum_required(VERSION 3.16)
project(CANViewer)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt5组件
find_package(Qt5 REQUIRED COMPONENTS Core Widgets)

# 设置Qt5的MOC、UIC、RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 包含头文件目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# 源文件
set(SOURCES
    main.cpp
    mainwindow.cpp
    canthread.cpp
    canmodel.cpp
    motorcontrolwidget.cpp
)

# 头文件
set(HEADERS
    mainwindow.h
    canthread.h
    canmodel.h
    motorcontrolwidget.h
    controlcan.h
)

# 创建可执行文件
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# 链接Qt5库
target_link_libraries(${PROJECT_NAME} 
    Qt5::Core 
    Qt5::Widgets
    pthread
    ${CMAKE_CURRENT_SOURCE_DIR}/libcontrolcan.so
)

# 设置输出目录
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
