/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 func_01EBD7B8();

/* Fills and publishes the network function table (func_01EBD7B8). Returns 0. */
s32 net_init_api(void) {
    func_01EBD7B8();
    return 0;
}
