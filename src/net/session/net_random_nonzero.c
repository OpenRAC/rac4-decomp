/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

u32 dme_random_word(void);

/* Returns a random number from 1 to arg0-1. */
u32 net_random_nonzero(u32 limit)
{
    u32 value;

    do {
        value = dme_random_word() % limit;
    } while (value == 0);
    return value;
}
