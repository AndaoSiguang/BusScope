#ifndef FAKE_DATA_SOURCE_H
#define FAKE_DATA_SOURCE_H

#include <QObject>
#include <QElapsedTimer>
#include <QVector>
#include "packet_record.h"

class QTimer;

class FakeDataSource : public QObject
{
    Q_OBJECT
public:
    explicit FakeDataSource(QObject *parent = nullptr);

    void start();
    void stop();

private:
    QTimer *m_timer;
    QElapsedTimer m_clock;

    quint32 m_nextSerial;

    int m_intervalMs = 100;
    int m_countPerTick = 1;

signals:
    void rowsReady(const QVector<PacketRecord> &records);

};

#endif // FAKE_DATA_SOURCE_H
