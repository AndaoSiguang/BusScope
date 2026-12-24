#include "packet_table_model.h"

PacketTableModel::PacketTableModel(QObject *parent)
    : QAbstractTableModel(parent)
    , m_records(QVector<PacketRecord>())
{

}
int PacketTableModel::rowCount(const QModelIndex &parent) const
{
    if(parent.isValid())
        return 0;

    return m_records.size();
}

int PacketTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return 4;
}

QVariant PacketTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal){
        switch (section) {
        case 0:
            return tr("serial");
        case 1:
            return tr("time sample");
        case 2:
            return tr("channel");
        case 3:
            return tr("value");
        default:
            return QVariant();
        }
    }

    return QVariant();
}

QVariant PacketTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    if (index.row() < 0 || index.row() >= m_records.size())
        return QVariant();

    if (role == Qt::DisplayRole){
        switch(index.column())
        {
        case 0:
            return m_records[index.row()].serial;
        case 1:
            return m_records[index.row()].timestamp;
        case 2:
            return m_records[index.row()].channel;
        case 3:
            return m_records[index.row()].value;
        default:
            return QVariant();
        }
    }

    return QVariant();
}

void PacketTableModel::appendRows(const QVector<PacketRecord> &records)
{
    if (records.isEmpty()){
        return;
    }
    const int first = static_cast<int>(m_records.size());
    const int last = first + static_cast<int>(records.size()) - 1;
    beginInsertRows(QModelIndex(), first, last);

    for(auto record : records){
        m_records.append(record);
    }

    endInsertRows();
}

