
#include "packet.h"


uint16_t Packet::ComputeChecksum(void *data, int len)
{ 
  uint32_t sum = 0;
  uint16_t *ptr = static_cast<uint16_t*>(data);

  while (len > 1) {
    sum += *ptr++;
    len -= 2;
  }

  if (len == 1) {
    sum += *reinterpret_cast<uint8_t*>(ptr);
  }

  sum = (sum >> 16) + (sum & 0xffff);
  sum += (sum >> 16);
  
  return static_cast<uint16_t>(~sum);
}
