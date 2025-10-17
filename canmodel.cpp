#include "canmodel.h"
#include <QColor>

CANModel::CANModel(QObject *parent)
    : QAbstractTableModel(parent)
    , m_maxRows(10000)
    , m_filterId(0)
    , m_filterEnabled(false)
{
}

int CANModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_dataList.size();
}

int CANModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return 7; // 时间, 通道, 方向, ID, 长度, 数据, 类型
}

QVariant CANModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_dataList.size()) {
        return QVariant();
    }
    
    const CANData &data = m_dataList.at(index.row());
    
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case 0: // 时间
            return data.timestamp.toString("hh:mm:ss.zzz");
        case 1: // 通道
            return QString("CAN%1").arg(data.channel + 1);
        case 2: // 方向
            return data.direction == 0 ? "RX" : "TX";
        case 3: // ID
            return QString("0x%1").arg(data.id, 0, 16).toUpper();
        case 4: // 长度
            return QString::number(data.dataLen);
        case 5: // 数据
            {
                QString dataStr;
                for (int i = 0; i < data.dataLen; i++) {
                    if (i > 0) dataStr += " ";
                    dataStr += QString("%1").arg(data.data[i], 2, 16, QChar('0')).toUpper();
                }
                return dataStr;
            }
        case 6: // 类型
            {
                QString type;
                if (data.isExtended) type += "EXT";
                if (data.isRemote) type += "RTR";
                if (type.isEmpty()) type = "STD";
                return type;
            }
        }
    } else if (role == Qt::BackgroundRole) {
        // 根据方向设置背景色
        if (data.direction == 0) { // 接收
            return QColor(240, 255, 240); // 浅绿色
        } else { // 发送
            return QColor(255, 240, 240); // 浅红色
        }
    } else if (role == Qt::TextAlignmentRole) {
        return Qt::AlignCenter;
    }
    
    return QVariant();
}

QVariant CANModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
        case 0: return "时间";
        case 1: return "通道";
        case 2: return "方向";
        case 3: return "ID";
        case 4: return "长度";
        case 5: return "数据";
        case 6: return "类型";
        }
    }
    
    return QVariant();
}

void CANModel::addData(const CANData &data)
{
    // 检查滤波
    if (m_filterEnabled && isFiltered(data)) {
        return;
    }
    
    beginInsertRows(QModelIndex(), m_dataList.size(), m_dataList.size());
    m_dataList.append(data);
    
    // 限制最大行数
    if (m_dataList.size() > m_maxRows) {
        beginRemoveRows(QModelIndex(), 0, 0);
        m_dataList.removeFirst();
        endRemoveRows();
    }
    
    endInsertRows();
    
    emit dataAdded(data);
}

void CANModel::clearData()
{
    beginResetModel();
    m_dataList.clear();
    endResetModel();
}

void CANModel::setMaxRows(int maxRows)
{
    m_maxRows = maxRows;
    
    // 如果当前数据超过新的最大行数，删除多余的数据
    if (m_dataList.size() > m_maxRows) {
        int removeCount = m_dataList.size() - m_maxRows;
        beginRemoveRows(QModelIndex(), 0, removeCount - 1);
        for (int i = 0; i < removeCount; i++) {
            m_dataList.removeFirst();
        }
        endRemoveRows();
    }
}

CANData CANModel::getData(int row) const
{
    if (row >= 0 && row < m_dataList.size()) {
        return m_dataList.at(row);
    }
    return CANData();
}

void CANModel::setFilter(uint32_t filterId, bool enabled)
{
    m_filterId = filterId;
    m_filterEnabled = enabled;
}

bool CANModel::isFiltered(const CANData &data) const
{
    if (!m_filterEnabled) {
        return false;
    }
    
    return data.id != m_filterId;
}
