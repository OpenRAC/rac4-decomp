#include "common.h"
#include "names/net.h"

/* Returns whether the timer is running (its pause time is 0). */
s32 timer_is_running(u8 *timer) {
    return *(u32 *)(timer + 4) == 0;
}
