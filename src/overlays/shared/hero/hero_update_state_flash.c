#include "common.h"
#include "names/levels.h"

extern void func_005EBBE8(s32, void *);
extern void func_L00_005E3648(s32, s32, s32, s32);
extern void func_L00_005E3660(s32, s32 *, s32 *, s32 *);
extern void hero_sync_part_colors(u8 *);

// While in state 0x7F/0x90/0x81 for under 30 frames, save the object's +0x38 and flash its colour; restore it afterwards.
void hero_update_state_flash(u8 *hero) {
    s32 r, g, b;
    s32 state;
    s32 flashing;

    state = *(s32 *)(hero + 0x25CC);
    flashing = 0;
    if (state == 0x7F || state == 0x90 || state == 0x81) {
        flashing = *(s32 *)(hero + 0x370) < 0x1E;
    }
    if (flashing) {
        if (*(s32 *)(hero + 0x2DE8) == 0) {
            *(s64 *)(hero + 0x2DE0) = *(s64 *)(*(s32 *)(hero + 0x2EF0) + 0x38);
            *(s32 *)(hero + 0x2DE8) = 1;
        }
        func_L00_005E3660(*(s32 *)(hero + 0x2EF0), &r, &g, &b);
        if (*(s32 *)(hero + 0x370) % 4 < 3) {
            r = 0;
            g = 0;
            b = 0;
        } else {
            r = 0x90;
            g = 0x90;
            b = 0xF0;
        }
        func_L00_005E3648(*(s32 *)(hero + 0x2EF0), r, g, b);
        hero_sync_part_colors(hero);
    } else if (*(s32 *)(hero + 0x2DE8) != 0) {
        *(s64 *)(*(s32 *)(hero + 0x2EF0) + 0x38) = *(s64 *)(hero + 0x2DE0);
        *(s32 *)(hero + 0x2DE8) = 0;
    }
    func_005EBBE8(*(s32 *)(hero + 0x2EF0), hero + 0x2EBC);
}
