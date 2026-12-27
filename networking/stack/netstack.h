#pragma once
#include "kt/kt.h"
#include "networking/net.h"

void netstack_init(void);
void netstack_receive(const void* frame, vkt_u64 len);
int netstack_send_udp(vkt_u64 dst_ip, vkt_u16 dst_port, vkt_u16 src_port, const void* data, vkt_u64 len);
