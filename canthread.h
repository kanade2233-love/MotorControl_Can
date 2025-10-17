#ifndef CANTHREAD_H
#define CANTHREAD_H

#include <QThread>
#include <QMutex>
#include <QTimer>
#include <QQueue>
#include "controlcan.h"
#include "canmodel.h"

class CANThread : public QThread
{
    Q_OBJECT

public:
    explicit CANThread(QObject *parent = nullptr);
    ~CANThread();
    
    // 设备控制
    bool openDevice();
    void closeDevice();
    bool isDeviceOpen() const;
    
    // CAN配置
    bool initCAN(int channel, int baudRate);
    bool startCAN(int channel);
    bool resetCAN(int channel);
    
    // 数据收发
    bool sendFrame(const CANData &data);
    void setReceiveTimeout(int timeout);
    
    // 设备信息
    QString getDeviceInfo() const;
    QStringList getAvailableDevices() const;

signals:
    void dataReceived(const CANData &data);
    void deviceStatusChanged(bool connected);
    void errorOccurred(const QString &error);
    void statisticsUpdated(int rxCount, int txCount, int errorCount);

protected:
    void run() override;

private slots:
    void processReceivedData();

private:
    void findDevices();
    bool setupDevice();
    void cleanupDevice();
    
    // 设备状态
    bool m_deviceOpen;
    bool m_running;
    VCI_BOARD_INFO m_boardInfo;
    QString m_deviceSerial;
    
    // CAN配置
    int m_currentChannel;
    int m_baudRate;
    int m_receiveTimeout;
    
    // 数据队列
    QQueue<VCI_CAN_OBJ> m_receiveQueue;
    QMutex m_queueMutex;
    
    // 统计信息
    int m_rxCount;
    int m_txCount;
    int m_errorCount;
    
    // 定时器
    QTimer *m_processTimer;
};

#endif // CANTHREAD_H
