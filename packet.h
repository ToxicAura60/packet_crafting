#ifndef PACKET_H
#define PACKET_H

#include <cstdint>

class Packet {
  public:
    virtual ~Packet() = default;

    virtual void send() = 0;

  protected:
    uint16_t ComputeChecksum(void *data, int len);
};

#endif
