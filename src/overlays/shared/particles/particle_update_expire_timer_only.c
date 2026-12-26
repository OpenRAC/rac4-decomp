#include "common.h"
#include "names/game.h"
#include "names/levels.h"

s32 timer_tick_short(s32);                             /* extern */
void particle_free(s32);                               /* extern */

/* Frees the particle when its lifetime timer runs out. */
void particle_update_expire_timer_only(s32 particle) {
    if (timer_tick_short(particle + 0xA) != 0) {
        particle_free(particle);
    }
}
