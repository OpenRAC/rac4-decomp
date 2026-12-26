#include "common.h"
#include "names/levels.h"

/* Adds one to the moby's state timer (the halfword at 0x6A). */
void moby_advance_state_timer(u8 *moby) {
    *(u16 *)(moby + 0x6A) += 1;
}
