/* Native check: MATCH (masked bytes).
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00163300 nonmatching/core/func_00163300.c --diff
 *
 * This draft needs a three-word small-data object at D_0021E0D8.
 * src/core/00162D60.c already defines that symbol as a scalar, so the
 * draft's definition duplicates it. Landing requires agreeing on the
 * shared storage layout and updating its existing declaration/definition.
 */
#include "common.h"

extern u8 D_0021DC18[];
extern u8 D_0021DC20[3];
s32 D_0021E0D8[3] __attribute__((section(".sdata"))) = {0};

/* Advances the timers of active entries with no pending bytes. */
void func_00163300(void) {
    s32 i = 0;
    u8 *flags = D_0021DC18;
    s32 active = 1;
    u8 *timer = D_0021DC20;
    s32 *state = D_0021E0D8;

    do {
        u8 *flag = (u8 *)((u32)i + (u32)flags);
        if (*state == active && *flag == 0) {
            if (*timer == 0) {
                *state = 0;
            } else {
                --*timer;
            }
        }
        ++timer;
        ++state;
    } while (++i < 3);
}
