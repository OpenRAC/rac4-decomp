#include "common.h"
#include "names/game.h"

s32 timer_tick_short(s32);                             /* extern */
void particle_free(s32);                               /* extern */

/* Frees the particle when its lifetime timer runs out. */
void func_L00_006187C8(s32 particle) {
    if (timer_tick_short(particle + 0xA) != 0) {
        particle_free(particle);
    }
}
