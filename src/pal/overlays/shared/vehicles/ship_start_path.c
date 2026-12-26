#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"
extern void moby_unit_enable(u8 *);
extern void path_store_segment_lengths_l10(void *);
extern s32 spawn_effect_class_dispatch(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(u8 *, u8, s32);
extern u8 D_L10_002227A0;
extern void *level_splines_l10[];

// Clear the pvar timers, follow the path table, reset the moby and enter state 2.
void ship_start_path(u8 *moby) {
    u8 *vars;
    s32 i;
    u8 *cursor;
    void *entry;

    vars = *(u8 **)(moby + 0xAC);
    vars[0x425] = 0;
    moby_unit_enable(moby);
    vars[0x450] = 0;
    i = 1;
    vars[0x451] = 0;
    cursor = vars + 0x453;
    do {
        *cursor = 0;
        i -= 1;
        cursor -= 1;
    } while (i >= 0);
    entry = level_splines_l10[*(s32 *)(vars + 0x3FC)];
    if (entry != 0) {
        path_store_segment_lengths_l10(entry);
    }
    spawn_effect_class_dispatch((s32)&D_L10_002227A0, (s32)moby, (s32)(moby + 0x10),
                      (s32)(moby + 0xF0), 0, 0, 0);
    moby_set_state(moby, 2, 1);
}
