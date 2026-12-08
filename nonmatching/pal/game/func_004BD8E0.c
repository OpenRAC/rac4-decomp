/* PAL near miss.
 * SIZE ours 180 / disc 176.
 * The loop hoists the list address and uses a different result-bypass branch.
 * The __pal name selects the PAL 176-byte body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_004BD8E0__pal nonmatching/pal/game/func_004BD8E0.c --diff
 */

#include "common.h"

extern s32 func_00505B20(void);
extern u8 D_0030A6F0[];

static inline u8 *get_entry(u8 *p, s32 i) {
    if (i < 0) {
        i = *(s32 *)(p + 0x54);
        if (i < 0) {
            return 0;
        }
    }
    return (u8 *)((u32)*(u8 **)(p + 0x34) + (u32)i * 0x18U);
}

/* Finds the first visible row that does not carry kind 1. */
s32 func_004BD8E0__pal(void) {
    s32 result;
    u8 *base;
    u8 *p;
    s32 i;
    u8 *e;

    base = (u8 *)((u32)func_00505B20() * 0x534U + (u32)D_0030A6F0);
    result = -1;
    if (*(s32 *)(base + 0x518) > 0) {
        i = 0;
        do {
            p = base + 0x4C8;
            if (result == -1) {
                e = *(u8 **)(get_entry(p, i) + 8);
                if (*(s32 *)(e + 8) != 1) {
                    result = (*(u8 *)(e + 1) == 0) ? i : result;
                }
            }
            i = (s32)((u32)i + 1U);
        } while (i < *(s32 *)(p + 0x50));
    }
    return result;
}
