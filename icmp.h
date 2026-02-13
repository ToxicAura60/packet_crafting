#ifndef ICMP_H
#define ICMP_H

#include <cstdint>
#include "packet.h"

class ICMP: public Packet  {
  public:
    void send() override;
};


#endif
