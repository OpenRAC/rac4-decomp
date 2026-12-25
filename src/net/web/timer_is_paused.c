/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 timer_is_running();

/* Returns whether the timer is paused. */
s32 timer_is_paused(void) {
    return timer_is_running() == 0;
}
