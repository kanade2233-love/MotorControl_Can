#include <QApplication>
#include <QDebug>
#include "motorcontrolwidget.h"
#include "canthread.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    qDebug() << "创建CANThread...";
    CANThread *canThread = new CANThread();
    
    qDebug() << "创建MotorControlWidget...";
    MotorControlWidget *widget = new MotorControlWidget(canThread);
    
    qDebug() << "显示窗口...";
    widget->show();
    
    qDebug() << "启动事件循环...";
    return app.exec();
}




