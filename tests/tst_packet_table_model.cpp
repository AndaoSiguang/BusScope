#include "models/packet_table_model.h"

#include <QtTest>

class TstPacketTableModel : public QObject
{
    Q_OBJECT

private slots:
    void appendRowsAddsRows(){
        PacketTableModel model;

        QVector<PacketRecord> records;
        for(int i = 0; i < 10; ++i){
            records.append(PacketRecord{
                static_cast<quint32>(i + 1),
                static_cast<qint64>(i * 100),
                static_cast<quint8>(i % 4),
                static_cast<qint32>(i)
            });
        }
        model.appendRows(records);

        QCOMPARE(model.rowCount(), 10);
    }
};

QTEST_GUILESS_MAIN(TstPacketTableModel)
#include "tst_packet_table_model.moc"

