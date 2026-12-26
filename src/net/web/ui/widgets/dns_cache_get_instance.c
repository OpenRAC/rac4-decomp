/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

void libc_atexit(void *);
void dns_cache_clear(void *);
extern s32 net_id_cache_initialized[];
extern s32 D_001B7FE0[];
void dns_cache_destruct();

/* Returns the single table at D_001B7FE0; on first use clears it and registers `dns_cache_destruct` to
   run at exit, probably through atexit. */
void *dns_cache_get_instance(void) {
    if (net_id_cache_initialized[0] == 0) {
        dns_cache_clear(D_001B7FE0);
        net_id_cache_initialized[0] = 1;
        libc_atexit(dns_cache_destruct);
    }
    return D_001B7FE0;
}
