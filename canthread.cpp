#include "canthread.h"
#include <QDebug>
#include <QMutexLocker>

CANThread::CANThread(QObject *parent)
    : QThread(parent)
    , m_deviceOpen(false)
    , m_running(false)
    , m_currentChannel(0)
    , m_baudRate(0) // 125K
    , m_receiveTimeout(100)
    , m_rxCount(0)
    , m_txCount(0)
    , m_errorCount(0)
{
    m_processTimer = new QTimer;
    m_processTimer->moveToThread(this);
    m_processTimer->setSingleShot(false);
    m_processTimer->setInterval(10); // 10ms处理一次
    
    connect(m_processTimer, &QTimer::timeout, this, &CANThread::processReceivedData);
}

CANThread::~CANThread()
{
    if (m_running) {
        m_running = false;
        wait();
    }
    
    if (m_deviceOpen) {
        cleanupDevice();
    }
}

bool CANThread::openDevice()
{
    if (m_deviceOpen) {
        return true;
    }
    
    // 查找设备
    findDevices();
    
    // 打开设备
    if (VCI_OpenDevice(VCI_USBCAN2, 0, 0) != 1) {
        emit errorOccurred("无法打开USB-CAN设备");
        return false;
    }
    
    // 读取设备信息
    if (VCI_ReadBoardInfo(VCI_USBCAN2, 0, &m_boardInfo) != 1) {
        emit errorOccurred("无法读取设备信息");
        VCI_CloseDevice(VCI_USBCAN2, 0);
        return false;
    }
    
    m_deviceOpen = true;
    emit deviceStatusChanged(true);
    
    return true;
}

void CANThread::closeDevice()
{
    if (!m_deviceOpen) {
        return;
    }
    
    m_running = false;
    if (isRunning()) {
        wait();
    }
    
    cleanupDevice();
    m_deviceOpen = false;
    emit deviceStatusChanged(false);
}

bool CANThread::isDeviceOpen() const
{
    return m_deviceOpen;
}

bool CANThread::initCAN(int channel, int baudRate)
{
    if (!m_deviceOpen) {
        return false;
    }
    
    m_currentChannel = channel;
    m_baudRate = baudRate;
    
    // CAN初始化配置
    VCI_INIT_CONFIG can_config = {0};
    can_config.AccCode = 0;
    can_config.AccMask = 0xFFFFFFFF;
    can_config.Filter = 1;
    can_config.Mode = 0;
    
    // 根据波特率设置时序参数
    switch (baudRate) {
    case 0: // 125K
        can_config.Timing0 = 0x03;
        can_config.Timing1 = 0x1C;
        break;
    case 1: // 250K
        can_config.Timing0 = 0x01;
        can_config.Timing1 = 0x1C;
        break;
    case 2: // 500K
        can_config.Timing0 = 0x00;
        can_config.Timing1 = 0x1C;
        break;
    case 3: // 1M
        can_config.Timing0 = 0x00;
        can_config.Timing1 = 0x14;
        break;
    default:
        can_config.Timing0 = 0x00;
        can_config.Timing1 = 0x1C;
        break;
    }
    
    if (VCI_InitCAN(VCI_USBCAN2, 0, channel, &can_config) != 1) {
        emit errorOccurred(QString("初始化CAN%1失败").arg(channel + 1));
        return false;
    }
    
    qDebug() << "CAN" << (channel + 1) << "初始化成功，波特率:" << baudRate;
    return true;
}

bool CANThread::startCAN(int channel)
{
    if (!m_deviceOpen) {
        return false;
    }
    
    if (VCI_StartCAN(VCI_USBCAN2, 0, channel) != 1) {
        emit errorOccurred(QString("启动CAN%1失败").arg(channel + 1));
        return false;
    }
    
    qDebug() << "CAN" << (channel + 1) << "启动成功";
    
    // 启动接收线程
    if (!isRunning()) {
        m_running = true;
        start();
        qDebug() << "接收线程已启动";
    }
    
    return true;
}

bool CANThread::resetCAN(int channel)
{
    if (!m_deviceOpen) {
        return false;
    }
    
    return VCI_ResetCAN(VCI_USBCAN2, 0, channel) == 1;
}

bool CANThread::sendFrame(const CANData &data)
{
    if (!m_deviceOpen) {
        return false;
    }
    
    VCI_CAN_OBJ sendObj = {0};
    sendObj.ID = data.id;
    sendObj.RemoteFlag = data.isRemote ? 1 : 0;
    sendObj.ExternFlag = data.isExtended ? 1 : 0;
    sendObj.DataLen = data.dataLen;
    sendObj.SendType = 0;
    sendObj.TimeFlag = 0;
    sendObj.TimeStamp = 0;
    
    for (int i = 0; i < data.dataLen; i++) {
        sendObj.Data[i] = data.data[i];
    }
    
    DWORD result = VCI_Transmit(VCI_USBCAN2, 0, m_currentChannel, &sendObj, 1);
    
    if (result == 1) {
        m_txCount++;
        return true;
    } else {
        m_errorCount++;
        emit errorOccurred(QString("发送失败，返回值: %1").arg(result));
        return false;
    }
}

void CANThread::setReceiveTimeout(int timeout)
{
    m_receiveTimeout = timeout;
}

QString CANThread::getDeviceInfo() const
{
    if (!m_deviceOpen) {
        return "设备未连接";
    }
    
    QString serialNum = QString::fromLatin1(m_boardInfo.str_Serial_Num, 20);
    QString hwType = QString::fromLatin1(m_boardInfo.str_hw_Type, 40);
    
    return QString("序列号: %1, 硬件: %2")
           .arg(serialNum.trimmed())
           .arg(hwType.trimmed());
}

QStringList CANThread::getAvailableDevices() const
{
    QStringList devices;
    
    VCI_BOARD_INFO devInfoArray[50] = {0};
    DWORD deviceCount = VCI_FindUsbDevice2(devInfoArray);
    
    for (DWORD i = 0; i < deviceCount; i++) {
        QString serialNum = QString::fromLatin1(devInfoArray[i].str_Serial_Num, 20);
        QString hwType = QString::fromLatin1(devInfoArray[i].str_hw_Type, 40);
        
        devices << QString("设备%1: %2 (%3)")
                   .arg(i)
                   .arg(serialNum.trimmed())
                   .arg(hwType.trimmed());
    }
    
    return devices;
}

void CANThread::run()
{
    if (!m_deviceOpen) {
        return;
    }
    
    m_processTimer->start();
    
    VCI_CAN_OBJ rec[3000];
    int ind = 0;
    
    while (m_running) {
        // 接收CAN数据
        int reclen = VCI_Receive(VCI_USBCAN2, 0, ind, rec, 3000, m_receiveTimeout);
        
        if (reclen > 0) {

            qDebug() << "接收到" << reclen << "帧数据，通道:" << ind;
            QMutexLocker locker(&m_queueMutex);
            for(int j = 0; j < reclen; j++) {
                qDebug() << "CAN" << ind+1 << " RX ID:" <<  QString::number(rec[j].ID, 16) << " DataLen:" <<  rec[j].DataLen;
                QByteArray dataHex = QByteArray::fromRawData((const char*)rec[j].Data, 8);
                qDebug() << "接收到Data:" << dataHex.toHex(' ').toUpper();
            }
            for (int i = 0; i < reclen; i++) {
                // 将通道信息存储到队列中
                VCI_CAN_OBJ obj = rec[i];
                obj.Reserved[0] = ind; // 使用Reserved字段存储通道信息
                m_receiveQueue.enqueue(obj);
            }
            m_rxCount += reclen;
        }
        
        ind = !ind; // 切换通道
        msleep(1); // 短暂延时
    }
    
    m_processTimer->stop();
}

void CANThread::processReceivedData()
{
    QMutexLocker locker(&m_queueMutex);
    
    while (!m_receiveQueue.isEmpty()) {
        VCI_CAN_OBJ obj = m_receiveQueue.dequeue();
        
        // 从Reserved字段获取通道信息
        int channel = obj.Reserved[0];
        CANData data(obj, channel, 0); // 0表示接收
        emit dataReceived(data);
    }
    
    // 定期发送统计信息
    static int counter = 0;
    if (++counter % 100 == 0) {
        emit statisticsUpdated(m_rxCount, m_txCount, m_errorCount);
    }
}

void CANThread::findDevices()
{
    VCI_BOARD_INFO devInfoArray[50] = {0};
    DWORD deviceCount = VCI_FindUsbDevice2(devInfoArray);
    
    if (deviceCount > 0) {
        // 使用第一个设备的信息
        memcpy(&m_boardInfo, &devInfoArray[0], sizeof(VCI_BOARD_INFO));
        m_deviceSerial = QString::fromLatin1(m_boardInfo.str_Serial_Num, 20).trimmed();
    }
}

bool CANThread::setupDevice()
{
    // 设备设置逻辑
    return true;
}

void CANThread::cleanupDevice()
{
    if (m_deviceOpen) {
        VCI_ResetCAN(VCI_USBCAN2, 0, 0);
        VCI_ResetCAN(VCI_USBCAN2, 0, 1);
        VCI_CloseDevice(VCI_USBCAN2, 0);
    }
}
