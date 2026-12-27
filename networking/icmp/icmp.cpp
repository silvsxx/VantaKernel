#include "networking/icmp/icmp.h"
#include "kt/kt.h"

void icmp_init(void) { }
void icmp_handle(const void* packet, vkt_u64 len) { (void)packet;(void)len; }
int icmp_send_echo(vkt_u32 dst_ip, vkt_u16 id, vkt_u16 seq) { (void)dst_ip;(void)id;(void)seq; return 0; }
