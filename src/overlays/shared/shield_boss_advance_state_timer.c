/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0x6A];
    u16 state_time;
};

s32 func_L00_005FC990(void *);
s32 shield_boss_is_dead();

/* Unless the moby is in mode 2 state 0x11, advances its state timer (stopping at 0xFFFF) and
   runs its update. */
void shield_boss_advance_state_timer(Moby *moby) {
    u16 state_time;

    if (shield_boss_is_dead() == 0) {
        state_time = moby->state_time;
        if (state_time <= 0xFFFEU) {
            moby->state_time = (u16) (state_time + 1);
        }
        func_L00_005FC990(moby);
    }
}
