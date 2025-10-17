#include "motorcontrolwidget.h"
#include <QDebug>
#include <QMessageBox>
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QLabel>
#include <QSlider>
#include <QSpinBox>
#include <QProgressBar>
#include <QCheckBox>
#include <QTimer>
#include <QDateTime>

MotorControlWidget::MotorControlWidget(CANThread *canThread, QWidget *parent)
    : QWidget(parent)
    , m_canThread(canThread)
    , m_statusTimer(nullptr)
    , m_canStarted(false)
    , m_motorEnabled(false)
    , m_motorRunning(false)
    , m_positionMode(false)
    , m_currentSpeed(0)
    , m_tcValue(0)
    , m_currentPosition(0)
{
    setupUI();
    setupConnections();

    // 创建状态更新定时器
    m_statusTimer = new QTimer(this);
    m_statusTimer->setInterval(1000); // 1秒更新一次
    connect(m_statusTimer, &QTimer::timeout, this, &MotorControlWidget::onUpdateStatus);
    m_statusTimer->start();

    updateMotorStatus();
}

MotorControlWidget::~MotorControlWidget()
{
    if (m_statusTimer) {
        m_statusTimer->stop();
    }
}

void MotorControlWidget::setupUI()
{
    setWindowTitle("电机控制面板");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // CAN控制组
    m_canControlGroup = new QGroupBox("CAN网络控制");
    QGridLayout *canLayout = new QGridLayout(m_canControlGroup);

    m_startCANBtn = new QPushButton("启动CAN网络");
    m_stopCANBtn = new QPushButton("停止CAN网络");
    m_stopCANBtn->setEnabled(false);
    m_canStatusLabel = new QLabel("状态: 未启动");

    canLayout->addWidget(m_startCANBtn, 0, 0);
    canLayout->addWidget(m_stopCANBtn, 0, 1);
    canLayout->addWidget(m_canStatusLabel, 1, 0, 1, 2);

    // 电机控制组
    m_motorControlGroup = new QGroupBox("电机控制");
    QGridLayout *motorLayout = new QGridLayout(m_motorControlGroup);

    m_enableMotorBtn = new QPushButton("使能电机");
    m_disableMotorBtn = new QPushButton("失能电机");
    m_clearErrorBtn = new QPushButton("清除错误");
    m_setSpeedModeBtn = new QPushButton("设置速度模式");
    m_setPositionModeBtn = new QPushButton("设置位置模式");
    m_motorStatusLabel = new QLabel("状态: 未使能");

    motorLayout->addWidget(m_enableMotorBtn, 0, 0);
    motorLayout->addWidget(m_disableMotorBtn, 0, 1);
    motorLayout->addWidget(m_clearErrorBtn, 1, 0);
    motorLayout->addWidget(m_setSpeedModeBtn, 1, 1);
    motorLayout->addWidget(m_setPositionModeBtn, 2, 0);
    motorLayout->addWidget(m_motorStatusLabel, 3, 0, 1, 2);

    // 速度控制组
    m_speedControlGroup = new QGroupBox("速度控制");
    QGridLayout *speedLayout = new QGridLayout(m_speedControlGroup);

    m_speedSlider = new QSlider(Qt::Horizontal);
    m_speedSlider->setRange(-1000, 1000);
    m_speedSlider->setValue(0);
    m_speedSlider->setTickPosition(QSlider::TicksBelow);
    m_speedSlider->setTickInterval(100);

    m_speedSpinBox = new QSpinBox;
    m_speedSpinBox->setRange(-1000, 1000);
    m_speedSpinBox->setValue(0);
    m_speedSpinBox->setSuffix(" rpm");

    m_setSpeedBtn = new QPushButton("设置速度");
    m_startMotorBtn = new QPushButton("开始运行");
    m_stopMotorBtn = new QPushButton("停止运行");
    m_speedLabel = new QLabel("当前速度: 0 rpm");

    speedLayout->addWidget(new QLabel("速度设置:"), 0, 0);
    speedLayout->addWidget(m_speedSlider, 0, 1);
    speedLayout->addWidget(m_speedSpinBox, 0, 2);
    speedLayout->addWidget(m_setSpeedBtn, 0, 3);
    speedLayout->addWidget(m_startMotorBtn, 1, 0);
    speedLayout->addWidget(m_stopMotorBtn, 1, 1);
    speedLayout->addWidget(m_speedLabel, 2, 0, 1, 4);

    // 位置控制组
    m_positionControlGroup = new QGroupBox("位置控制");
    QGridLayout *positionLayout = new QGridLayout(m_positionControlGroup);

    m_positionSpinBox = new QSpinBox;
    m_positionSpinBox->setRange(-1000000, 1000000);
    m_positionSpinBox->setValue(0);
    m_positionSpinBox->setSuffix(" 脉冲");

    m_setPositionBtn = new QPushButton("设置相对位置");
    m_setAbsolutePositionBtn = new QPushButton("设置绝对位置");
    m_setZeroPositionBtn = new QPushButton("设置零位");
    m_startPositionMoveBtn = new QPushButton("开始位置移动");
    m_positionLabel = new QLabel("当前位置: 0 脉冲");

    positionLayout->addWidget(new QLabel("位置设置:"), 0, 0);
    positionLayout->addWidget(m_positionSpinBox, 0, 1);
    positionLayout->addWidget(m_setPositionBtn, 0, 2);
    positionLayout->addWidget(m_setAbsolutePositionBtn, 1, 0);
    positionLayout->addWidget(m_setZeroPositionBtn, 1, 1);
    positionLayout->addWidget(m_startPositionMoveBtn, 1, 2);
    positionLayout->addWidget(m_positionLabel, 2, 0, 1, 3);

    // 查询功能组
    m_queryGroup = new QGroupBox("查询功能");
    QGridLayout *queryLayout = new QGridLayout(m_queryGroup);

    m_querySpeedBtn = new QPushButton("查询转速");
    m_queryTCBtn = new QPushButton("查询TC值");
    m_queryResultLabel = new QLabel("查询结果: 无");
    m_autoQueryCheck = new QCheckBox("自动查询");

    queryLayout->addWidget(m_querySpeedBtn, 0, 0);
    queryLayout->addWidget(m_queryTCBtn, 0, 1);
    queryLayout->addWidget(m_autoQueryCheck, 0, 2);
    queryLayout->addWidget(m_queryResultLabel, 1, 0, 1, 3);

    // 状态显示组
    m_statusGroup = new QGroupBox("状态显示");
    QGridLayout *statusLayout = new QGridLayout(m_statusGroup);

    m_speedProgressBar = new QProgressBar;
    m_speedProgressBar->setRange(-1000, 1000);
    m_speedProgressBar->setValue(0);
    m_speedProgressBar->setFormat("速度: %v rpm");

    m_currentSpeedLabel = new QLabel("当前转速: 0 rpm");
    m_tcValueLabel = new QLabel("TC值: 0");

    statusLayout->addWidget(m_speedProgressBar, 0, 0, 1, 2);
    statusLayout->addWidget(m_currentSpeedLabel, 1, 0);
    statusLayout->addWidget(m_tcValueLabel, 1, 1);

    // 组装主布局
    mainLayout->addWidget(m_canControlGroup);
    mainLayout->addWidget(m_motorControlGroup);
    mainLayout->addWidget(m_speedControlGroup);
    mainLayout->addWidget(m_positionControlGroup);
    mainLayout->addWidget(m_queryGroup);
    mainLayout->addWidget(m_statusGroup);
    mainLayout->addStretch();
}

void MotorControlWidget::setupConnections()
{
    // CAN控制连接
    connect(m_startCANBtn, &QPushButton::clicked, this, &MotorControlWidget::onStartCAN);
    connect(m_stopCANBtn, &QPushButton::clicked, this, &MotorControlWidget::onStopCAN);

    // 电机控制连接
    connect(m_enableMotorBtn, &QPushButton::clicked, this, &MotorControlWidget::onEnableMotor);
    connect(m_disableMotorBtn, &QPushButton::clicked, this, &MotorControlWidget::onDisableMotor);
    connect(m_clearErrorBtn, &QPushButton::clicked, this, &MotorControlWidget::onClearError);
    connect(m_setSpeedModeBtn, &QPushButton::clicked, this, &MotorControlWidget::onSetSpeedMode);
    connect(m_setPositionModeBtn, &QPushButton::clicked, this, &MotorControlWidget::onSetPositionMode);

    // 速度控制连接
    connect(m_speedSlider, &QSlider::valueChanged, this, &MotorControlWidget::onSpeedSliderChanged);
    connect(m_speedSlider, &QSlider::valueChanged, m_speedSpinBox, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::setValue));
    connect(m_speedSpinBox, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged), m_speedSlider, &QSlider::setValue);
    connect(m_setSpeedBtn, &QPushButton::clicked, this, &MotorControlWidget::onSetSpeed);
    connect(m_startMotorBtn, &QPushButton::clicked, this, &MotorControlWidget::onStartMotor);
    connect(m_stopMotorBtn, &QPushButton::clicked, this, &MotorControlWidget::onStopMotor);

    // 位置控制连接
    connect(m_setPositionBtn, &QPushButton::clicked, this, &MotorControlWidget::onSetPosition);
    connect(m_setAbsolutePositionBtn, &QPushButton::clicked, this, &MotorControlWidget::onSetAbsolutePosition);
    connect(m_setZeroPositionBtn, &QPushButton::clicked, this, &MotorControlWidget::onSetZeroPosition);
    connect(m_startPositionMoveBtn, &QPushButton::clicked, this, &MotorControlWidget::onStartPositionMove);

    // 查询功能连接
    connect(m_querySpeedBtn, &QPushButton::clicked, this, &MotorControlWidget::onQuerySpeed);
    connect(m_queryTCBtn, &QPushButton::clicked, this, &MotorControlWidget::onQueryTC);
}

void MotorControlWidget::sendCANFrame(uint32_t id, const QByteArray &data)
{
    if (!m_canThread || !m_canThread->isDeviceOpen()) {
        QMessageBox::warning(this, "错误", "CAN设备未连接");
        return;
    }

    CANData canData;
    canData.id = id;
    canData.dataLen = qMin(data.size(), 8);
    canData.direction = 1; // 发送
    canData.timestamp = QDateTime::currentDateTime();
    canData.isExtended = false;
    canData.isRemote = false;

    for (int i = 0; i < canData.dataLen; ++i) {
        canData.data[i] = static_cast<uint8_t>(data[i]);
    }

    if (m_canThread->sendFrame(canData)) {
        qDebug() << "发送CAN帧: ID=0x" << QString::number(id, 16)
                 << "数据:" << data.toHex(' ').toUpper();
    } else {
        QMessageBox::warning(this, "错误", "发送CAN帧失败");
    }
}

void MotorControlWidget::updateMotorStatus()
{
    m_startCANBtn->setEnabled(!m_canStarted);
    m_stopCANBtn->setEnabled(m_canStarted);

    m_enableMotorBtn->setEnabled(m_canStarted && !m_motorEnabled);
    m_disableMotorBtn->setEnabled(m_canStarted && m_motorEnabled);
    m_clearErrorBtn->setEnabled(m_canStarted);
    m_setSpeedModeBtn->setEnabled(m_canStarted);
    m_setPositionModeBtn->setEnabled(m_canStarted);

    m_setSpeedBtn->setEnabled(m_canStarted && m_motorEnabled && !m_positionMode);
    m_startMotorBtn->setEnabled(m_canStarted && m_motorEnabled && !m_motorRunning && !m_positionMode);
    m_stopMotorBtn->setEnabled(m_canStarted && m_motorEnabled && m_motorRunning);

    // 位置控制按钮状态
    m_setPositionBtn->setEnabled(m_canStarted && m_motorEnabled && m_positionMode);
    m_setAbsolutePositionBtn->setEnabled(m_canStarted && m_motorEnabled && m_positionMode);
    m_setZeroPositionBtn->setEnabled(m_canStarted && m_motorEnabled && m_positionMode);
    m_startPositionMoveBtn->setEnabled(m_canStarted && m_motorEnabled && m_positionMode && !m_motorRunning);

    m_querySpeedBtn->setEnabled(m_canStarted);
    m_queryTCBtn->setEnabled(m_canStarted);

    // 更新状态标签
    m_canStatusLabel->setText(QString("CAN状态: %1").arg(m_canStarted ? "已启动" : "未启动"));
    m_motorStatusLabel->setText(QString("电机状态: %1 | 模式: %2").arg(m_motorEnabled ? "已使能" : "未使能").arg(m_positionMode ? "位置模式" : "速度模式"));
    m_speedLabel->setText(QString("当前速度: %1 rpm").arg(m_currentSpeed));
    m_positionLabel->setText(QString("当前位置: %1 脉冲").arg(m_currentPosition));

    // 更新进度条
    m_speedProgressBar->setValue(m_currentSpeed);
    m_currentSpeedLabel->setText(QString("当前转速: %1 rpm").arg(m_currentSpeed));
}

void MotorControlWidget::onStartCAN()
{
    // 发送启动CAN网络指令: 000 2 01 00
    QByteArray data;
    data.append(static_cast<char>(0x01));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x000, data);

    m_canStarted = true;
    updateMotorStatus();
    qDebug() << "启动CAN网络";
}

void MotorControlWidget::onStopCAN()
{
    // 发送失能指令: 37F 8 4D 4F 00 00 00 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x4D));
    data.append(static_cast<char>(0x4F));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    m_canStarted = false;
    m_motorEnabled = false;
    m_motorRunning = false;
    updateMotorStatus();
    qDebug() << "停止CAN网络";
}

void MotorControlWidget::onEnableMotor()
{
    // 发送使能指令: 37F 8 4D 4F 00 00 01 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x4D));
    data.append(static_cast<char>(0x4F));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x01));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    m_motorEnabled = true;
    updateMotorStatus();
    qDebug() << "使能电机";
}

void MotorControlWidget::onDisableMotor()
{
    // 发送失能指令: 37F 8 4D 4F 00 00 00 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x4D));
    data.append(static_cast<char>(0x4F));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    m_motorEnabled = false;
    m_motorRunning = false;
    updateMotorStatus();
    qDebug() << "失能电机";
}

void MotorControlWidget::onClearError()
{
    // 发送清除错误指令: 37F 8 46 52 00 00 01 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x46));
    data.append(static_cast<char>(0x52));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x01));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    qDebug() << "清除错误";
}

void MotorControlWidget::onSetSpeedMode()
{
    // 发送速度模式指令: 37F 8 55 4D 00 00 02 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x55));
    data.append(static_cast<char>(0x4D));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x02));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    m_positionMode = false;
    updateMotorStatus();
    qDebug() << "设置速度模式";
}

void MotorControlWidget::onSetPositionMode()
{
    // 发送位置模式指令: 37F 8 55 4D 00 00 03 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x55));
    data.append(static_cast<char>(0x4D));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x03));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    m_positionMode = true;
    updateMotorStatus();
    qDebug() << "设置位置模式";
}

void MotorControlWidget::onSetSpeed()
{
    int rpm = m_speedSpinBox->value();  // UI输入转速
    double rps = rpm / 60.0;            // 转换为每秒转数
    int32_t jv = static_cast<int32_t>(rps * 131072); // 分辨率=2^17=131072

    QByteArray data;
    data.append(static_cast<char>(0x4A));
    data.append(static_cast<char>(0x56));
    data.append(static_cast<char>(0x00)); // 保留
    data.append(static_cast<char>(0x00)); // 保留

    // JV 速度值，小端序（低位在前）
    data.append(static_cast<char>(jv & 0xFF));
    data.append(static_cast<char>((jv >> 8) & 0xFF));
    data.append(static_cast<char>((jv >> 16) & 0xFF));
    data.append(static_cast<char>((jv >> 24) & 0xFF));

    sendCANFrame(0x37F, data);

    qDebug().noquote() 
    << QString("设置速度: %1 rps → JV=%2 (0x%3)")
       .arg(rps)
       .arg(jv)
       .arg(QString::number(static_cast<uint32_t>(jv), 16).rightJustified(8, '0'))
    << "帧数据:" << data.toHex(' ').toUpper();
}

void MotorControlWidget::onStartMotor()
{
    // 发送开始运行指令: 37F 8 42 47 00 00 00 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x42));
    data.append(static_cast<char>(0x47));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    m_motorRunning = true;
    updateMotorStatus();
    qDebug() << "开始运行电机";
}

void MotorControlWidget::onStopMotor()
{
    // 发送停止运行指令: 37F 8 53 54 00 00 00 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x53));
    data.append(static_cast<char>(0x54));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    m_motorRunning = false;
    updateMotorStatus();
    qDebug() << "停止运行电机";
}

void MotorControlWidget::onQuerySpeed()
{
    // 发送查询转速指令: 37F 8 54 53 00 40 00 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x54));
    data.append(static_cast<char>(0x53));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x40));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    qDebug() << "查询电机转速";
}

void MotorControlWidget::onQueryTC()
{
    // 发送查询TC值指令: 37F 8 54 43 00 40 00 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x54));
    data.append(static_cast<char>(0x43));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x40));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    qDebug() << "查询TC值";
}

void MotorControlWidget::onSpeedSliderChanged(int value)
{
    m_speedSpinBox->blockSignals(true);
    m_speedSpinBox->setValue(value);
    m_speedSpinBox->blockSignals(false);
}

void MotorControlWidget::onUpdateStatus()
{
    if (m_autoQueryCheck->isChecked()) {
        onQuerySpeed();
        onQueryTC();
    }
}

// 位置模式控制函数
void MotorControlWidget::onSetPosition()
{
    int position = m_positionSpinBox->value();
    
    // 发送相对位置指令: 37F 8 50 52 00 00 [位置值低字节] [位置值高字节] 00 00
    QByteArray data;
    data.append(static_cast<char>(0x50));
    data.append(static_cast<char>(0x52));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(position & 0xFF));        // 位置值低字节
    data.append(static_cast<char>((position >> 8) & 0xFF)); // 位置值高字节
    data.append(static_cast<char>((position >> 16) & 0xFF));
    data.append(static_cast<char>((position >> 24) & 0xFF));
    sendCANFrame(0x37F, data);

    qDebug() << "设置相对位置:" << position;
}

void MotorControlWidget::onSetAbsolutePosition()
{
    int position = m_positionSpinBox->value();
    
    // 发送绝对位置指令: 37F 8 50 41 00 00 [位置值低字节] [位置值高字节] 00 00
    QByteArray data;
    data.append(static_cast<char>(0x50));
    data.append(static_cast<char>(0x41));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(position & 0xFF));        // 位置值低字节
    data.append(static_cast<char>((position >> 8) & 0xFF)); // 位置值高字节
    data.append(static_cast<char>((position >> 16) & 0xFF));
    data.append(static_cast<char>((position >> 24) & 0xFF));
    sendCANFrame(0x37F, data);

    qDebug() << "设置绝对位置:" << position;
}

void MotorControlWidget::onSetZeroPosition()
{
    // 发送设置零位指令: 37F 8 50 62 00 00 00 00 00 00
    QByteArray data;
    data.append(static_cast<char>(0x50));
    data.append(static_cast<char>(0x62));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x00));
    sendCANFrame(0x37F, data);

    qDebug() << "设置零位";
}
