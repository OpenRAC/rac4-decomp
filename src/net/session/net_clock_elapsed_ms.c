/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_clock_ms_since();

/* Forwards its arguments to `net_clock_ms_since`, giving the milliseconds elapsed since a timestamp. */
s32 net_clock_elapsed_ms(void) {
    return net_clock_ms_since();
}
