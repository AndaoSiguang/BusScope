#ifndef PACKET_TABLE_MODEL_H
#define PACKET_TABLE_MODEL_H

#include <QAbstractTableModel>
#include "packet_record.h"
#include <QVector>

class PacketTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit PacketTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex & parent) const override;
    int columnCount(const QModelIndex & parent) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    QVariant data(const QModelIndex &index, int role) const override;

private:
    QVector<PacketRecord> m_records;

    void initRecords();
};

#endif // PACKET_TABLE_MODEL_H
