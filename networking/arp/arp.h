#pragma once
#include "kt/kt.h"

void arp_init(void);
int arp_resolve(vkt_u32 ip, unsigned char* mac_out);
void arp_handle(const void* packet, vkt_u64 len);
