#include "networking/arp/arp.h"
#include "kt/kt.h"

static unsigned char arp_cache[256][6];
static vkt_u32 arp_ips[256];
static int arp_count = 0;

void arp_init(void) { arp_count = 0; }

int arp_resolve(vkt_u32 ip, unsigned char* mac_out) {
    for (int i = 0; i < arp_count; ++i) {
        if (arp_ips[i] == ip) {
            for (int j = 0; j < 6; ++j) mac_out[j] = arp_cache[i][j];
            return 0;
        }
    }
    return -1;
}

void arp_handle(const void* packet, vkt_u64 len) {
    (void)packet; (void)len;
}
