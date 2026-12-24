#include "fake_data_source.h"
#include <QTimer>

FakeDataSource::FakeDataSource(QObject *parent)
    : QObject(parent), m_timer(new QTimer(this))
    , m_nextSerial(1)
{
    m_clock.start();
    connect(m_timer, &QTimer::timeout, this, [this](){
        QVector<PacketRecord> records;
        records.reserve(m_countPerTick);
        for (int i = 0; i < m_countPerTick; ++i){
            PacketRecord record = {
                m_nextSerial,
                static_cast<qint64>(this->m_clock.elapsed()),
                static_cast<quint8>((m_nextSerial - 1) % 4),
                static_cast<qint32>((m_nextSerial++ % 200) - 100)
            };
            records.append(record);
        }

        emit rowsReady(records);
    });
}

void FakeDataSource::start()
{
    m_timer->start(m_intervalMs);
}

void FakeDataSource::stop()
{
    m_timer->stop();
}
