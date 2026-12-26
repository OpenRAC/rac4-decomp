#include "common.h"
#include "names/levels.h"

// Call `net_resolver_abort_mp`(0).

extern void net_resolver_abort_mp(s32 arg0);

void net_resolver_abort_default_mp(void) {
    net_resolver_abort_mp(0);
}
