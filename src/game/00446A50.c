#include "common.h"
#include "names/game.h"

s32 timer_tick(void *);
extern s32 D_23596C_[];
#define D_23596C (D_23596C_[0])

/* Counts down the timer at D_23596C by one tick. */
void func_00446A50(void) {
    timer_tick(&D_23596C);
}
