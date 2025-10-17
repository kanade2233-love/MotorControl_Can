#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTableWidget>
#include <QComboBox>
#include <QSpinBox>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QStatusBar>
#include <QProgressBar>
#include <QCheckBox>
#include <QTabWidget>
#include <QPlainTextEdit>
#include <QHeaderView>
#include <QMessageBox>
#include <QCloseEvent>
#include "canthread.h"
#include "canmodel.h"
#include "motorcontrolwidget.h"

QT_BEGIN_NAMESPACE
class QAction;
class QMenu;
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onSendClicked();
    void onClearClicked();
    void onFilterChanged();
    void onChannelChanged();
    void onBaudRateChanged();
    void updateStatistics();
    void onDataReceived(const CANData &data);
    void onDeviceStatusChanged(bool connected);
    void onErrorOccurred(const QString &error);

private:
    void setupUI();
    void setupMenuBar();
    void setupStatusBar();
    void setupConnections();
    void updateUI();
    void logMessage(const QString &message);
    void updateDeviceInfo();

    // UI组件
    QTabWidget *m_tabWidget;
    
    // 主控制面板
    QWidget *m_mainWidget;
    QGroupBox *m_deviceGroup;
    QGroupBox *m_configGroup;
    QGroupBox *m_sendGroup;
    QGroupBox *m_filterGroup;
    
    // 设备控制
    QPushButton *m_connectBtn;
    QPushButton *m_disconnectBtn;
    QLabel *m_deviceStatusLabel;
    QLabel *m_deviceInfoLabel;
    
    // 配置参数
    QComboBox *m_channelCombo;
    QComboBox *m_baudRateCombo;
    QSpinBox *m_timeoutSpin;
    QCheckBox *m_autoScrollCheck;
    
    // 发送控制
    QLineEdit *m_idEdit;
    QLineEdit *m_dataEdit;
    QPushButton *m_sendBtn;
    QCheckBox *m_loopSendCheck;
    QSpinBox *m_loopIntervalSpin;
    
    // 滤波设置
    QLineEdit *m_filterIdEdit;
    QCheckBox *m_filterEnableCheck;
    QPushButton *m_filterApplyBtn;
    
    // 数据显示
    QTableWidget *m_dataTable;
    QPlainTextEdit *m_logText;
    QPushButton *m_clearBtn;
    
    // 统计信息
    QLabel *m_rxCountLabel;
    QLabel *m_txCountLabel;
    QLabel *m_errorCountLabel;
    QProgressBar *m_rxRateBar;
    
    // 状态栏
    QLabel *m_statusLabel;
    QLabel *m_timeLabel;
    
    // 核心组件
    CANThread *m_canThread;
    CANModel *m_canModel;
    MotorControlWidget *m_motorControlWidget;
    QTimer *m_updateTimer;
    
    // 状态变量
    bool m_isConnected;
    int m_rxCount;
    int m_txCount;
    int m_errorCount;
};

#endif // MAINWINDOW_H
