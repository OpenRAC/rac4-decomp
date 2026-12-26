/* cflags: @ee296 -O2 -G8 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern s32 beam_weapon_init_ribbons(void *a, void *b, void *c);
s32 beam_weapon_ribbon_first_start_values;
s32 beam_weapon_ribbon_second_start_values;
/* Resets the moby's two beam ribbons at vars+0x60 to their stored starting values. */
void beam_weapon_reset_ribbons(void *moby) {
    beam_weapon_init_ribbons((char *)*(void **)((char *)moby + 0xAC) + 0x60, &beam_weapon_ribbon_first_start_values, &beam_weapon_ribbon_second_start_values);
}
