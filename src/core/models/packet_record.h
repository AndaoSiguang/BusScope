#ifndef PACKET_RECORD_H
#define PACKET_RECORD_H

struct PacketRecord
{
    unsigned int serial;
    unsigned int timestamp;
    unsigned int channel;
    unsigned int value;
};

#endif // PACKET_RECORD_H
