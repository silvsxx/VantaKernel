#pragma once
#include "kt/kt.h"

void icmp_init(void);
void icmp_handle(const void* packet, vkt_u64 len);
int icmp_send_echo(vkt_u32 dst_ip, vkt_u16 id, vkt_u16 seq);
