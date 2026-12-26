/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 net_resolver_abort_mp(s32);
s32 net_resolver_abort_default_mp(s32, s32, s32);

/* Calls `net_resolver_abort_mp` with 0 and `net_resolver_abort_default_mp`, then returns 0. */
s32 dnas_transport_abort_net_waits(void) {
    net_resolver_abort_mp(0);
    net_resolver_abort_default_mp(0, 0, 0);
    return 0;
}
