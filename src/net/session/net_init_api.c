/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_udp_api_init();

/* Fills and publishes the network function table (`net_udp_api_init`). Returns 0. */
s32 net_init_api(void) {
    net_udp_api_init();
    return 0;
}
