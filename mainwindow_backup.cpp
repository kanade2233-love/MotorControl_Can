#include "mainwindow.h"
#include <QApplication>
#include <QMenuBar>
#include <QToolBar>
#include <QFileDialog>
#include <QTextStream>
#include <QStandardPaths>
#include <QDesktopServices>
#include <QUrl>
#include <QDateTime>
#include <QMessageBox>
#include <QAbstractItemView>
#include <QScrollBar>
#include <QHeaderView>
#include <QTableWidgetItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_isConnected(false)
    , m_rxCount(0)
    , m_txCount(0)
    , m_errorCount(0)
{
    setupUI();
    setupMenuBar();
    setupStatusBar();
    setupConnections();
    
    // 初始化CAN线程和模型
    m_canThread = new CANThread(this);
    m_canModel = new CANModel(this);
    
    // 连接信号槽
    connect(m_canThread, &CANThread::dataReceived, this, &MainWindow::onDataReceived);
    connect(m_canThread, &CANThread::deviceStatusChanged, this, &MainWindow::onDeviceStatusChanged);
    connect(m_canThread, &CANThread::errorOccurred, this, &MainWindow::onErrorOccurred);
    connect(m_canModel, &CANModel::dataAdded, [this](const CANData &data) {
        // 将数据添加到表格
        int row = m_dataTable->rowCount();
        m_dataTable->insertRow(row);
        
        m_dataTable->setItem(row, 0, new QTableWidgetItem(data.timestamp.toString("hh:mm:ss.zzz")));
        m_dataTable->setItem(row, 1, new QTableWidgetItem(QString("CAN%1").arg(data.channel + 1)));
        m_dataTable->setItem(row, 2, new QTableWidgetItem(data.direction == 0 ? "RX" : "TX"));
        m_dataTable->setItem(row, 3, new QTableWidgetItem(QString("0x%1").arg(data.id, 0, 16).toUpper()));
        m_dataTable->setItem(row, 4, new QTableWidgetItem(QString::number(data.dataLen)));
        
        QString dataStr;
        for (int i = 0; i < data.dataLen; i++) {
            if (i > 0) dataStr += " ";
            dataStr += QString("%1").arg(data.data[i], 2, 16, QChar('0')).toUpper();
        }
        m_dataTable->setItem(row, 5, new QTableWidgetItem(dataStr));
        
        QString type;
        if (data.isExtended) type += "EXT";
        if (data.isRemote) type += "RTR";
        if (type.isEmpty()) type = "STD";
        m_dataTable->setItem(row, 6, new QTableWidgetItem(type));
        
        // 限制行数
        if (m_dataTable->rowCount() > 10000) {
            m_dataTable->removeRow(0);
        }
        
        if (m_autoScrollCheck->isChecked()) {
            m_dataTable->scrollToBottom();
        }
    });
    
    // 启动更新定时器
    m_updateTimer = new QTimer(this);
    m_updateTimer->setInterval(1000); // 1秒更新一次
    connect(m_updateTimer, &QTimer::timeout, this, &MainWindow::updateStatistics);
    m_updateTimer->start();
    
    updateUI();
    logMessage("CAN Viewer 已启动");
}

MainWindow::~MainWindow()
{
    if (m_isConnected) {
        m_canThread->closeDevice();
    }
}

void MainWindow::setupUI()
{
    setWindowTitle("CAN数据监控工具");
    setMinimumSize(1200, 800);
    resize(1400, 900);
    
    // 创建主部件
    m_mainWidget = new QWidget;
    setCentralWidget(m_mainWidget);
    
    // 创建标签页
    m_tabWidget = new QTabWidget;
    
    // 主控制面板
    QWidget *controlWidget = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(controlWidget);
    
    // 设备控制组
    m_deviceGroup = new QGroupBox("设备控制");
    QGridLayout *deviceLayout = new QGridLayout(m_deviceGroup);
    
    m_connectBtn = new QPushButton("连接设备");
    m_disconnectBtn = new QPushButton("断开设备");
    m_disconnectBtn->setEnabled(false);
    
    m_deviceStatusLabel = new QLabel("状态: 未连接");
    m_deviceInfoLabel = new QLabel("设备信息: 无");
    
    deviceLayout->addWidget(m_connectBtn, 0, 0);
    deviceLayout->addWidget(m_disconnectBtn, 0, 1);
    deviceLayout->addWidget(m_deviceStatusLabel, 1, 0, 1, 2);
    deviceLayout->addWidget(m_deviceInfoLabel, 2, 0, 1, 2);
    
    // CAN配置组
    m_configGroup = new QGroupBox("CAN配置");
    QGridLayout *configLayout = new QGridLayout(m_configGroup);
    
    configLayout->addWidget(new QLabel("通道:"), 0, 0);
    m_channelCombo = new QComboBox;
    m_channelCombo->addItems({"CAN1", "CAN2"});
    configLayout->addWidget(m_channelCombo, 0, 1);
    
    configLayout->addWidget(new QLabel("波特率:"), 1, 0);
    m_baudRateCombo = new QComboBox;
    m_baudRateCombo->addItems({"125K", "250K", "500K", "1M"});
    m_baudRateCombo->setCurrentText("125K");
    configLayout->addWidget(m_baudRateCombo, 1, 1);
    
    configLayout->addWidget(new QLabel("超时(ms):"), 2, 0);
    m_timeoutSpin = new QSpinBox;
    m_timeoutSpin->setRange(10, 10000);
    m_timeoutSpin->setValue(100);
    configLayout->addWidget(m_timeoutSpin, 2, 1);
    
    m_autoScrollCheck = new QCheckBox("自动滚动");
    m_autoScrollCheck->setChecked(true);
    configLayout->addWidget(m_autoScrollCheck, 3, 0, 1, 2);
    
    // 发送控制组
    m_sendGroup = new QGroupBox("数据发送");
    QGridLayout *sendLayout = new QGridLayout(m_sendGroup);
    
    sendLayout->addWidget(new QLabel("ID (HEX):"), 0, 0);
    m_idEdit = new QLineEdit;
    m_idEdit->setPlaceholderText("例如: 123");
    sendLayout->addWidget(m_idEdit, 0, 1);
    
    sendLayout->addWidget(new QLabel("数据 (HEX):"), 1, 0);
    m_dataEdit = new QLineEdit;
    m_dataEdit->setPlaceholderText("例如: 01 02 03 04");
    sendLayout->addWidget(m_dataEdit, 1, 1);
    
    m_sendBtn = new QPushButton("发送");
    m_sendBtn->setEnabled(false);
    sendLayout->addWidget(m_sendBtn, 2, 0);
    
    m_loopSendCheck = new QCheckBox("循环发送");
    sendLayout->addWidget(m_loopSendCheck, 2, 1);
    
    sendLayout->addWidget(new QLabel("间隔(ms):"), 3, 0);
    m_loopIntervalSpin = new QSpinBox;
    m_loopIntervalSpin->setRange(10, 10000);
    m_loopIntervalSpin->setValue(1000);
    m_loopIntervalSpin->setEnabled(false);
    sendLayout->addWidget(m_loopIntervalSpin, 3, 1);
    
    connect(m_loopSendCheck, &QCheckBox::toggled, 
            m_loopIntervalSpin, &QSpinBox::setEnabled);
    
    // 滤波设置组
    m_filterGroup = new QGroupBox("数据滤波");
    QGridLayout *filterLayout = new QGridLayout(m_filterGroup);
    
    m_filterEnableCheck = new QCheckBox("启用滤波");
    filterLayout->addWidget(m_filterEnableCheck, 0, 0);
    
    filterLayout->addWidget(new QLabel("ID (HEX):"), 1, 0);
    m_filterIdEdit = new QLineEdit;
    m_filterIdEdit->setPlaceholderText("例如: 123");
    filterLayout->addWidget(m_filterIdEdit, 1, 1);
    
    m_filterApplyBtn = new QPushButton("应用滤波");
    filterLayout->addWidget(m_filterApplyBtn, 2, 0, 1, 2);
    
    // 统计信息
    QGroupBox *statsGroup = new QGroupBox("统计信息");
    QGridLayout *statsLayout = new QGridLayout(statsGroup);
    
    statsLayout->addWidget(new QLabel("接收:"), 0, 0);
    m_rxCountLabel = new QLabel("0");
    statsLayout->addWidget(m_rxCountLabel, 0, 1);
    
    statsLayout->addWidget(new QLabel("发送:"), 1, 0);
    m_txCountLabel = new QLabel("0");
    statsLayout->addWidget(m_txCountLabel, 1, 1);
    
    statsLayout->addWidget(new QLabel("错误:"), 2, 0);
    m_errorCountLabel = new QLabel("0");
    statsLayout->addWidget(m_errorCountLabel, 2, 1);
    
    statsLayout->addWidget(new QLabel("接收率:"), 3, 0);
    m_rxRateBar = new QProgressBar;
    m_rxRateBar->setRange(0, 1000);
    statsLayout->addWidget(m_rxRateBar, 3, 1);
    
    // 组装控制面板
    QHBoxLayout *topLayout = new QHBoxLayout;
    topLayout->addWidget(m_deviceGroup);
    topLayout->addWidget(m_configGroup);
    
    QHBoxLayout *middleLayout = new QHBoxLayout;
    middleLayout->addWidget(m_sendGroup);
    middleLayout->addWidget(m_filterGroup);
    middleLayout->addWidget(statsGroup);
    
    mainLayout->addLayout(topLayout);
    mainLayout->addLayout(middleLayout);
    
    // 数据显示区域
    QGroupBox *dataGroup = new QGroupBox("CAN数据");
    QVBoxLayout *dataLayout = new QVBoxLayout(dataGroup);
    
    m_dataTable = new QTableWidget;
    m_dataTable->setColumnCount(7);
    QStringList headers = {"时间", "通道", "方向", "ID", "长度", "数据", "类型"};
    m_dataTable->setHorizontalHeaderLabels(headers);
    m_dataTable->horizontalHeader()->setStretchLastSection(true);
    m_dataTable->setAlternatingRowColors(true);
    m_dataTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    dataLayout->addWidget(m_dataTable);
    
    mainLayout->addWidget(dataGroup);
    
    // 日志区域
    QGroupBox *logGroup = new QGroupBox("日志");
    QVBoxLayout *logLayout = new QVBoxLayout(logGroup);
    
    QHBoxLayout *logControlLayout = new QHBoxLayout;
    m_clearBtn = new QPushButton("清空日志");
    logControlLayout->addWidget(m_clearBtn);
    logControlLayout->addStretch();
    logLayout->addLayout(logControlLayout);
    
    m_logText = new QPlainTextEdit;
    m_logText->setMaximumHeight(150);
    m_logText->setReadOnly(true);
    logLayout->addWidget(m_logText);
    
    mainLayout->addWidget(logGroup);
    
    // 添加到标签页
    m_tabWidget->addTab(controlWidget, "主控制");
    
    // 设置主布局
    QVBoxLayout *centralLayout = new QVBoxLayout(m_mainWidget);
    centralLayout->addWidget(m_tabWidget);
}

void MainWindow::setupMenuBar()
{
    QMenuBar *menuBar = this->menuBar();
    
    // 文件菜单
    QMenu *fileMenu = menuBar->addMenu("文件(&F)");
    
    QAction *exportAction = fileMenu->addAction("导出数据(&E)");
    connect(exportAction, &QAction::triggered, [this]() {
        QString fileName = QFileDialog::getSaveFileName(this, "导出CAN数据", 
            QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/can_data.csv",
            "CSV文件 (*.csv)");
        if (!fileName.isEmpty()) {
            // TODO: 实现数据导出功能
            logMessage("导出功能待实现");
        }
    });
    
    fileMenu->addSeparator();
    
    QAction *exitAction = fileMenu->addAction("退出(&X)");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    
    // 工具菜单
    QMenu *toolsMenu = menuBar->addMenu("工具(&T)");
    
    QAction *deviceScanAction = toolsMenu->addAction("扫描设备(&S)");
    connect(deviceScanAction, &QAction::triggered, [this]() {
        QStringList devices = m_canThread->getAvailableDevices();
        QString message = QString("找到 %1 个设备").arg(devices.size());
        if (!devices.isEmpty()) {
            message += "\n" + devices.join("\n");
        }
        QMessageBox::information(this, "设备扫描", message);
    });
    
    // 帮助菜单
    QMenu *helpMenu = menuBar->addMenu("帮助(&H)");
    
    QAction *aboutAction = helpMenu->addAction("关于(&A)");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "关于CAN Viewer", 
            "CAN数据监控工具 v1.0\n\n"
            "基于Qt5开发的CAN总线数据监控和发送工具\n"
            "支持USB-CAN设备的数据收发和实时监控");
    });
}

void MainWindow::setupStatusBar()
{
    m_statusLabel = new QLabel("就绪");
    m_timeLabel = new QLabel(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    
    statusBar()->addWidget(m_statusLabel);
    statusBar()->addPermanentWidget(m_timeLabel);
    
    // 更新时间标签
    QTimer *timeTimer = new QTimer(this);
    connect(timeTimer, &QTimer::timeout, [this]() {
        m_timeLabel->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    });
    timeTimer->start(1000);
}

void MainWindow::setupConnections()
{
    // 按钮连接
    connect(m_connectBtn, &QPushButton::clicked, this, &MainWindow::onConnectClicked);
    connect(m_disconnectBtn, &QPushButton::clicked, this, &MainWindow::onDisconnectClicked);
    connect(m_sendBtn, &QPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(m_filterApplyBtn, &QPushButton::clicked, this, &MainWindow::onFilterChanged);
    
    // 配置变化连接
    connect(m_channelCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &MainWindow::onChannelChanged);
    connect(m_baudRateCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &MainWindow::onBaudRateChanged);
}

void MainWindow::updateUI()
{
    m_connectBtn->setEnabled(!m_isConnected);
    m_disconnectBtn->setEnabled(m_isConnected);
    m_sendBtn->setEnabled(m_isConnected);
    
    if (m_isConnected) {
        m_deviceStatusLabel->setText("状态: 已连接");
        m_deviceStatusLabel->setStyleSheet("color: green");
    } else {
        m_deviceStatusLabel->setText("状态: 未连接");
        m_deviceStatusLabel->setStyleSheet("color: red");
    }
}

void MainWindow::logMessage(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss.zzz");
    m_logText->appendPlainText(QString("[%1] %2").arg(timestamp, message));
    
    if (m_autoScrollCheck->isChecked()) {
        m_logText->verticalScrollBar()->setValue(m_logText->verticalScrollBar()->maximum());
    }
}

void MainWindow::updateDeviceInfo()
{
    if (m_isConnected) {
        QString info = m_canThread->getDeviceInfo();
        m_deviceInfoLabel->setText("设备信息: " + info);
    } else {
        m_deviceInfoLabel->setText("设备信息: 无");
    }
}

void MainWindow::updateStatistics()
{
    m_rxCountLabel->setText(QString::number(m_rxCount));
    m_txCountLabel->setText(QString::number(m_txCount));
    m_errorCountLabel->setText(QString::number(m_errorCount));
    
    // 简单的接收率计算（每秒接收帧数）
    static int lastRxCount = 0;
    int rxRate = m_rxCount - lastRxCount;
    m_rxRateBar->setValue(qMin(rxRate, 1000));
    lastRxCount = m_rxCount;
}

void MainWindow::onConnectClicked()
{
    logMessage("正在连接设备...");
    m_statusLabel->setText("连接中...");
    
    if (m_canThread->openDevice()) {
        int channel = m_channelCombo->currentIndex();
        int baudRate = m_baudRateCombo->currentIndex();
        
        if (m_canThread->initCAN(channel, baudRate)) {
            if (m_canThread->startCAN(channel)) {
                m_isConnected = true;
                updateUI();
                updateDeviceInfo();
                logMessage("设备连接成功");
                m_statusLabel->setText("已连接");
            } else {
                logMessage("启动CAN失败");
                m_canThread->closeDevice();
            }
        } else {
            logMessage("初始化CAN失败");
            m_canThread->closeDevice();
        }
    } else {
        logMessage("打开设备失败");
        m_statusLabel->setText("连接失败");
    }
}

void MainWindow::onDisconnectClicked()
{
    logMessage("正在断开设备...");
    m_canThread->closeDevice();
    m_isConnected = false;
    updateUI();
    updateDeviceInfo();
    logMessage("设备已断开");
    m_statusLabel->setText("已断开");
}

void MainWindow::onSendClicked()
{
    if (!m_isConnected) return;
    
    // 解析ID
    bool ok;
    uint32_t id = m_idEdit->text().toUInt(&ok, 16);
    if (!ok) {
        QMessageBox::warning(this, "错误", "ID格式错误");
        return;
    }
    
    // 解析数据
    QStringList dataStrings = m_dataEdit->text().split(" ", Qt::SkipEmptyParts);
    if (dataStrings.isEmpty()) {
        QMessageBox::warning(this, "错误", "数据不能为空");
        return;
    }
    
    CANData sendData;
    sendData.id = id;
    sendData.dataLen = qMin(dataStrings.size(), 8);
    sendData.direction = 1; // 发送
    sendData.timestamp = QDateTime::currentDateTime();
    
    for (int i = 0; i < sendData.dataLen; i++) {
        uint32_t byteValue = dataStrings[i].toUInt(&ok, 16);
        if (!ok || byteValue > 0xFF) {
            QMessageBox::warning(this, "错误", QString("数据字节 %1 格式错误").arg(i + 1));
            return;
        }
        sendData.data[i] = static_cast<uint8_t>(byteValue);
    }
    
    if (m_canThread->sendFrame(sendData)) {
        m_txCount++;
        logMessage(QString("发送成功: ID=0x%1, 数据长度=%2")
                  .arg(id, 0, 16).arg(sendData.dataLen));
    } else {
        m_errorCount++;
        logMessage("发送失败");
    }
}

void MainWindow::onClearClicked()
{
    m_logText->clear();
    m_dataTable->setRowCount(0);
    m_canModel->clearData();
    m_rxCount = 0;
    m_txCount = 0;
    m_errorCount = 0;
    logMessage("数据已清空");
}

void MainWindow::onFilterChanged()
{
    bool enabled = m_filterEnableCheck->isChecked();
    bool ok;
    uint32_t filterId = m_filterIdEdit->text().toUInt(&ok, 16);
    
    if (enabled && !ok) {
        QMessageBox::warning(this, "错误", "滤波ID格式错误");
        return;
    }
    
    m_canModel->setFilter(filterId, enabled);
    logMessage(QString("滤波设置: %1, ID=0x%2")
              .arg(enabled ? "启用" : "禁用")
              .arg(filterId, 0, 16));
}

void MainWindow::onChannelChanged()
{
    logMessage(QString("通道切换到: %1").arg(m_channelCombo->currentText()));
}

void MainWindow::onBaudRateChanged()
{
    logMessage(QString("波特率切换到: %1").arg(m_baudRateCombo->currentText()));
}

void MainWindow::onDataReceived(const CANData &data)
{
    m_canModel->addData(data);
    m_rxCount++;
}

void MainWindow::onDeviceStatusChanged(bool connected)
{
    m_isConnected = connected;
    updateUI();
    updateDeviceInfo();
    
    if (connected) {
        logMessage("设备状态: 已连接");
    } else {
        logMessage("设备状态: 已断开");
    }
}

void MainWindow::onErrorOccurred(const QString &error)
{
    logMessage("错误: " + error);
    m_errorCount++;
    m_statusLabel->setText("错误");
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_isConnected) {
        int ret = QMessageBox::question(this, "确认退出", 
            "设备仍处于连接状态，确定要退出吗？",
            QMessageBox::Yes | QMessageBox::No);
        
        if (ret == QMessageBox::No) {
            event->ignore();
            return;
        }
        
        m_canThread->closeDevice();
    }
    
    event->accept();
}
