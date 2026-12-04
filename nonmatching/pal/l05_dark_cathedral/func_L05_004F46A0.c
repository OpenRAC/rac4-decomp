/* PAL SIZE ours 436 / disc 444. The save frame and slot scan still differ.
 * Reproduce with python3 tools/check_func.py --version pal func_L05_004F46A0 nonmatching/pal/l05_dark_cathedral/func_L05_004F46A0.c --diff
 */
#include "common.h"

typedef struct {
    f32 a;
    f32 b;
    f32 c;
} Triple;

extern s32 func_00472E40(s32);
extern f32 func_00475FB0(f32, f32, f32);
extern Triple D_003A72C0[];

/* Picks a free slot in 0x47E when it is unset, then lerps the three floats at 0x454. */
void func_L05_004F46A0(u8 *moby) {
    u8 *vars;
    s32 mask;
    s32 left;
    u8 *group;
    u8 *head;
    u8 **walk;
    s32 count;
    s32 n;
    u8 *other;
    s32 idx;
    s32 i;
    Triple *entry;

    vars = *(u8 **)(moby + 0xAC);
    if (vars[0x47E] == 0xFF) {
        mask = 0xF;
        left = 4;
        group = *(u8 **)(vars + 0x3C0);
        if (group != NULL) {
            head = group + 0xD0;
            n = *(s32 *)(head + 0x40);
            if (n > 0) {
                walk = (u8 **)head;
                count = n;
                do {
                    other = *walk;
                    if (other != NULL && other != moby && *(s16 *)(other + 0xBC) == 0x2123) {
                        idx = (*(u8 **)(other + 0xAC))[0x47E];
                        if (idx != 0xFF && ((mask >> idx) & 1) != 0) {
                            left -= 1;
                            mask &= ~(1 << idx);
                        }
                    }
                    walk += 1;
                    count -= 1;
                } while (count != 0);
            }
        }
        if (left != 0) {
            n = func_00472E40(left);
            for (i = 0; i < 4; i++) {
                if (((mask >> i) & 1) != 0) {
                    n -= 1;
                    if (n < 0) {
                        vars[0x47E] = (u8)i;
                        break;
                    }
                }
            }
        } else {
            vars[0x47E] = (u8)func_00472E40(4);
        }
    }
    idx = vars[0x47E];
    entry = &D_003A72C0[idx];
    *(f32 *)(vars + 0x454) = func_00475FB0(12.0f, 15.0f, entry->c);
    *(f32 *)(vars + 0x458) = func_00475FB0(-0.5235988f, 0.5235988f, entry->a);
    *(f32 *)(vars + 0x45C) = func_00475FB0(0.034906585f, 0.17453292f, entry->b);
}
