#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 timer_tick(void *);
extern s32 timed_entry_timer_short_view[];
#define D_23596C (D_23596C_[0])

/* Counts down the timer at `timed_entry_timer` by one tick. */
s32 timed_entry_timer_tick(void) {
    return timer_tick(&timed_entry_timer);
}
