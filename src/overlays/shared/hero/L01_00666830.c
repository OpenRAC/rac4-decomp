#include "common.h"
#include "names/level_01.h"

s32 func_L01_00666888(s32);
extern s32 hero_pointers_view[];
#define D_003660F8 (D_003660F8_[0])

/* Runs the per-player unlock pass for every non-null entry of the 10 hero pointers. */
void func_L01_00666830(void) {
    u32 slot_address;
    s32 slots_left;
    s32 hero;

    slot_address = (u32)&hero_pointers;
    slots_left = 9;
    hero = hero_pointers;
    do {
        slot_address += 4;
        slots_left -= 1;
        if (hero != 0) {
            func_L01_00666888(hero);
        }
        hero = *(s32 *)slot_address;
    } while (slots_left >= 0);
}
