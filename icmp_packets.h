#ifndef ICMP_PACKETS_H
#define ICMP_PACKETS_H

#include <cstdint>

#pragma pack(push,1)

struct IcmpHeader {
  uint8_t type;
  uint8_t code;
  uint16_t checksum;
};

struct IcmpEchoPacket {
  IcmpHeader hdr;
  uint16_t id;
  uint16_t sequence;
};

struct IcmpErrorPacket {
  IcmpHeader hdr;
  uint32_t unused;
  uint8_t data[28];
};

#pragma pack(pop)


#endif
