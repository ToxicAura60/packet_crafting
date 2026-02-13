#ifndef IPV4_H
#define IPV4_H

#include <cstdint>

#pragma pack(push,1)

struct IPv4Header {
  uint8_t  version_ihl;
  uint8_t  tos;
  uint16_t total_length;
  uint16_t identification;
  uint16_t flags_fragment;
  uint8_t  ttl;
  uint8_t  protocol;
  uint16_t checksum;
  uint32_t src;
  uint32_t dst;
};

#pragma pack(pop)

#endif
