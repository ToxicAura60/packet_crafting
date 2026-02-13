#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include "icmp.h"
#include <sys/socket.h>
#include <iostream>
#include "icmp_packets.h"
#include "ipv4.h"

void ICMP::send() {
  int sock = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
  if (sock < 0) { 
    std::cout << "Gagal membuat raw socket\n";
  }

  int one = 1;
  setsockopt(sock, IPPROTO_IP, IP_HDRINCL, &one, sizeof(one));

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  inet_pton(AF_INET, "1.1.1.1", &addr.sin_addr);

  uint8_t buffer[1500]{};
 
  /* ==================== ICMP ==================== */
  uint8_t *icmpStart = buffer + sizeof(IPv4Header);
  auto *icmp = reinterpret_cast<IcmpEchoPacket*>(icmpStart);

  size_t icmpSize = 0;

  icmp->hdr.type = 8;
  icmp->hdr.code = 0;
  icmp->id = htons(0xFFFF);
  icmp->sequence = htons(1);

  uint8_t *payload = icmpStart + sizeof(IcmpEchoPacket);

  memset(payload, 0xAB, 32);

  icmpSize = sizeof(IcmpEchoPacket) + 32;

  icmp->hdr.checksum = 0; 
  icmp->hdr.checksum = ComputeChecksum(icmp, icmpSize);

  /* ==================== IPV4 ==================== */

  auto *ip = reinterpret_cast<IPv4Header*>(buffer);

  ip->version_ihl = 0x45;
  ip->tos = 0;
  ip->total_length = htons(sizeof(IPv4Header) + icmpSize);
  ip->identification = htons(0x1234);
  ip->flags_fragment = 0;
  ip->ttl = 64;
  ip->protocol = IPPROTO_ICMP;
  ip->src = inet_addr("192.168.1.123");
  ip->dst = inet_addr("1.1.1.1");
  ip->checksum = 0;
  ip->checksum = ComputeChecksum(ip, sizeof(IPv4Header));


  size_t packetSize = sizeof(IPv4Header) + icmpSize;

  std::cout << "IP header size: " << sizeof(IPv4Header) << "\n";
std::cout << "ICMP size: " << icmpSize << "\n";

  ssize_t sent = sendto(sock, buffer, packetSize, 0, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));

  close(sock);

  if (sent < 0) {
       perror("sendto");
  } else {
    std::cout << "Berhasil\n";
  }
}

