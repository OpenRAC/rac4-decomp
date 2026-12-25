#include "common.h"
#include "names/game.h"

s32 timer_tick(void *);
extern s32 D_0023A76C[];

/* Ticks the text screen's frame timer. */
void func_L00_005AB350(void) {
    timer_tick(&D_0023A76C[0]);
}
