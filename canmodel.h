#ifndef CANMODEL_H
#define CANMODEL_H

#include <QAbstractTableModel>
#include <QList>
#include <QDateTime>
#include "controlcan.h"

// CAN数据结构
struct CANData {
    QDateTime timestamp;
    int channel;
    uint32_t id;
    uint8_t dataLen;
    uint8_t data[8];
    bool isExtended;
    bool isRemote;
    int direction; // 0=接收, 1=发送
    
    CANData() : channel(0), id(0), dataLen(0), isExtended(false), 
                isRemote(false), direction(0) {
        memset(data, 0, sizeof(data));
    }
    
    CANData(const VCI_CAN_OBJ &obj, int ch, int dir = 0) 
        : timestamp(QDateTime::currentDateTime()), channel(ch), 
          id(obj.ID), dataLen(obj.DataLen), isExtended(obj.ExternFlag),
          isRemote(obj.RemoteFlag), direction(dir) {
        memcpy(data, obj.Data, qMin(8, (int)obj.DataLen));
    }
};

class CANModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit CANModel(QObject *parent = nullptr);
    
    // QAbstractTableModel接口
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    
    // 数据管理
    void addData(const CANData &data);
    void clearData();
    void setMaxRows(int maxRows);
    CANData getData(int row) const;
    
    // 滤波功能
    void setFilter(uint32_t filterId, bool enabled);
    bool isFiltered(const CANData &data) const;

signals:
    void dataAdded(const CANData &data);

private:
    QList<CANData> m_dataList;
    int m_maxRows;
    uint32_t m_filterId;
    bool m_filterEnabled;
};

#endif // CANMODEL_H
