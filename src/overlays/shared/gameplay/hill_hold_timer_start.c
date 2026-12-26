#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    s32 remaining;
    s32 total;
    s32 f8;
    s32 fC;
} HillHoldTimer;

extern HillHoldTimer hill_hold_timers[];

/* Starts a countdown in the indexed record when none is running: sets the remaining and total
   values and clears two other words. */
void hill_hold_timer_start(s32 index, s32 duration) {
    if (hill_hold_timers[index].remaining <= 0) {
        hill_hold_timers[index].remaining = duration;
        hill_hold_timers[index].total = duration;
        hill_hold_timers[index].f8 = 0;
        hill_hold_timers[index].fC = 0;
    }
}
