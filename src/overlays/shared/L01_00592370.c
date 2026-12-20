#include "common.h"

/* Ported from func_L01_00445D30 in OpenRAC rac3-decomp (src/levels/shared/L01_004453B8.c at d1b8273958, GPL-3), with NTSC-U rac4 symbols. */
extern u8 *D_00222DE8;
extern s32 D_00222D60;
extern s16 *D_00222DE0;
extern s16 *D_0028BFE0[];
extern u8 *D_00222D14;
extern u16 D_00222DE4;
s32 func_L01_00592370(u8 **out, u8 *start, s32 a2, s32 a3) {
    s16 *p;
    s32 neg;
    s32 idx;
    *out = 0;
    if (start != D_00222DE8) {
        if (D_00222D60 < start[33]) {
            goto fail;
        }
        D_00222DE8 = 0;
        D_00222DE0 = D_0028BFE0[start[33]];
        if (D_00222DE0 == 0) {
        fail:
            return -1;
        }
        D_00222DE0 = D_00222DE0 - 1;
        do {
            p = D_00222DE0;
            D_00222DE0 = p + 1;
            idx = p[1] & 0x7FFF;
            D_00222DE4 = idx;
            D_00222DE8 = D_00222D14 + (idx << 8);
            if (p[1] < 0) {
                goto fail;
            }
        } while (start != D_00222DE8);
    } else if (*D_00222DE0 < 0) {
        goto fail;
    }
    do {
        p = D_00222DE0;
        D_00222DE0 = p + 1;
        idx = p[1] & 0x7FFF;
        D_00222DE4 = idx;
        D_00222DE8 = D_00222D14 + (idx << 8);
        *out = D_00222DE8;
        neg = (s8)D_00222DE8[32] < 0;
        if (!a2) {
            if (a3) {
                continue;
            }
            if (!neg) {
                goto ret0;
            }
        } else if (!a3 || neg) {
        ret0:
            return 0;
        }
    } while (*D_00222DE0 >= 0);
    *out = 0;
    return -1;
}
