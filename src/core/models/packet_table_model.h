#ifndef PACKET_TABLE_MODEL_H
#define PACKET_TABLE_MODEL_H

#include <QObject>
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

public slots:
    void appendRows(const QVector<PacketRecord>& records);

private:
    QVector<PacketRecord> m_records;
};

#endif // PACKET_TABLE_MODEL_H
