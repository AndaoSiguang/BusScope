#ifndef PACKET_RECORD_H
#define PACKET_RECORD_H
#include <QObject>

struct PacketRecord
{
    quint32 serial;
    qint64 timestamp;
    quint8 channel;
    qint32 value;
};

#endif // PACKET_RECORD_H
