/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005BC9B8(s32);
s32 func_L00_00607960(s32);

/* Frees the particle when its lifetime timer runs out. */
void particle_update_timed(s32 particle) {
    if (func_L00_005BC9B8(particle + 0xA) != 0) {
        func_L00_00607960(particle);
    }
}
