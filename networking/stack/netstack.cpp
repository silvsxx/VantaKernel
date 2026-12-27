#include "networking/stack/netstack.h"
#include "kt/kt.h"

static vkt_u32 our_ip = 0x0A000002; /* 10.0.0.2 */
static unsigned char our_mac[6] = {0x52,0x54,0x00,0x12,0x34,0x56};

void netstack_init(void) { }

void netstack_receive(const void* frame, vkt_u64 len) {
    (void)frame; (void)len;
    /* Parse Ethernet -> IP -> UDP. Placeholder for full stack. */
}

int netstack_send_udp(vkt_u64 dst_ip, vkt_u16 dst_port, vkt_u16 src_port, const void* data, vkt_u64 len) {
    (void)dst_ip;(void)dst_port;(void)src_port;(void)data;(void)len;
    return 0;
}
