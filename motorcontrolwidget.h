#ifndef MOTORCONTROLWIDGET_H
#define MOTORCONTROLWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QSpinBox>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QSlider>
#include <QProgressBar>
#include <QTimer>
#include <QCheckBox>
#include "canthread.h"

class MotorControlWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MotorControlWidget(CANThread *canThread, QWidget *parent = nullptr);
    ~MotorControlWidget();

private slots:
    void onStartCAN();
    void onStopCAN();
    void onEnableMotor();
    void onDisableMotor();
    void onClearError();
    void onSetSpeedMode();
    void onSetPositionMode();
    void onSetSpeed();
    void onStartMotor();
    void onStopMotor();
    void onQuerySpeed();
    void onQueryTC();
    void onSpeedSliderChanged(int value);
    void onUpdateStatus();
    // 位置模式控制
    void onSetPosition();
    void onSetAbsolutePosition();
    void onSetZeroPosition();
    void onStartPositionMove();

private:
    void setupUI();
    void setupConnections();
    void sendCANFrame(uint32_t id, const QByteArray &data);
    void updateMotorStatus();
    
    // UI组件
    QGroupBox *m_canControlGroup;
    QGroupBox *m_motorControlGroup;
    QGroupBox *m_speedControlGroup;
    QGroupBox *m_positionControlGroup;
    QGroupBox *m_statusGroup;
    
    // CAN控制
    QPushButton *m_startCANBtn;
    QPushButton *m_stopCANBtn;
    QLabel *m_canStatusLabel;
    
    // 电机控制
    QPushButton *m_enableMotorBtn;
    QPushButton *m_disableMotorBtn;
    QPushButton *m_clearErrorBtn;
    QPushButton *m_setSpeedModeBtn;
    QPushButton *m_setPositionModeBtn;
    QLabel *m_motorStatusLabel;
    
    // 速度控制
    QSlider *m_speedSlider;
    QSpinBox *m_speedSpinBox;
    QPushButton *m_setSpeedBtn;
    QPushButton *m_startMotorBtn;
    QPushButton *m_stopMotorBtn;
    QLabel *m_speedLabel;
    
    // 位置控制
    QSpinBox *m_positionSpinBox;
    QPushButton *m_setPositionBtn;
    QPushButton *m_setAbsolutePositionBtn;
    QPushButton *m_setZeroPositionBtn;
    QPushButton *m_startPositionMoveBtn;
    QLabel *m_positionLabel;
    
    // 查询功能
    QGroupBox *m_queryGroup;
    QPushButton *m_querySpeedBtn;
    QPushButton *m_queryTCBtn;
    QLabel *m_queryResultLabel;
    
    // 状态显示
    QProgressBar *m_speedProgressBar;
    QLabel *m_currentSpeedLabel;
    QLabel *m_tcValueLabel;
    QCheckBox *m_autoQueryCheck;
    
    // 核心组件
    CANThread *m_canThread;
    QTimer *m_statusTimer;
    
    // 状态变量
    bool m_canStarted;
    bool m_motorEnabled;
    bool m_motorRunning;
    bool m_positionMode;
    int m_currentSpeed;
    int m_tcValue;
    int m_currentPosition;
};

#endif // MOTORCONTROLWIDGET_H

