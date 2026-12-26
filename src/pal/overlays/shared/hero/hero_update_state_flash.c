#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_update_tint_level(s32, void *);
extern void moby_set_rgb_pal(s32, s32, s32, s32);
extern void moby_get_rgb(s32, s32 *, s32 *, s32 *);
extern void hero_sync_part_colors(u8 *);

// While in state 0x7F/0x90/0x81 for under 25 frames, save the object's +0x38 and flash its colour; restore it afterwards.
void hero_update_state_flash(u8 *hero) {
    s32 r, g, b;
    s32 state;
    s32 flashing;

    state = *(s32 *)(hero + 0x25CC);
    flashing = 0;
    if (state == 0x7F || state == 0x90 || state == 0x81) {
        flashing = *(s32 *)(hero + 0x370) < 0x19;
    }
    if (flashing) {
        if (*(s32 *)(hero + 0x2DE8) == 0) {
            *(s64 *)(hero + 0x2DE0) = *(s64 *)(*(s32 *)(hero + 0x2EF0) + 0x38);
            *(s32 *)(hero + 0x2DE8) = 1;
        }
        moby_get_rgb(*(s32 *)(hero + 0x2EF0), &r, &g, &b);
        if (*(s32 *)(hero + 0x370) % 4 < 3) {
            r = 0;
            g = 0;
            b = 0;
        } else {
            r = 0x90;
            g = 0x90;
            b = 0xF0;
        }
        moby_set_rgb_pal(*(s32 *)(hero + 0x2EF0), r, g, b);
        hero_sync_part_colors(hero);
    } else if (*(s32 *)(hero + 0x2DE8) != 0) {
        *(s64 *)(*(s32 *)(hero + 0x2EF0) + 0x38) = *(s64 *)(hero + 0x2DE0);
        *(s32 *)(hero + 0x2DE8) = 0;
    }
    moby_update_tint_level(*(s32 *)(hero + 0x2EF0), hero + 0x2EBC);
}
