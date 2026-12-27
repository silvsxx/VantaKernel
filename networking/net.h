#pragma once
#include "kt/kt.h"

/* Minimal networking structures. */
struct EthHeader {
    unsigned char dst[6];
    unsigned char src[6];
    unsigned short ethertype;
} __attribute__((packed));

struct Ipv4Header {
    unsigned char version_ihl;
    unsigned char tos;
    unsigned short total_length;
    unsigned short id;
    unsigned short flags_fragment;
    unsigned char ttl;
    unsigned char protocol;
    unsigned short checksum;
    unsigned int src_ip;
    unsigned int dst_ip;
} __attribute__((packed));

struct UdpHeader {
    unsigned short src_port;
    unsigned short dst_port;
    unsigned short length;
    unsigned short checksum;
} __attribute__((packed));

void net_init(void);
