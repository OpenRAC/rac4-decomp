/* C adapted from OpenRAC/rac3-decomp func_L01_00445D30. */
#include "common.h"

extern u8 *D_L01_00222EE8;
extern s32 D_L01_00222E60;
extern s16 *D_L01_00222EE0;
extern s16 *D_L01_0028C0E0[];
extern u8 *D_L01_00222E14;
extern u16 D_L01_00222EE4;

s32 func_L01_00596648(u8 **out, u8 *start, s32 a2, s32 a3) {
    s16 *p;
    s32 neg;
    s32 idx;
    *out = 0;
    if (start != D_L01_00222EE8) {
        if (D_L01_00222E60 < start[33]) {
            goto fail;
        }
        D_L01_00222EE8 = 0;
        D_L01_00222EE0 = D_L01_0028C0E0[start[33]];
        if (D_L01_00222EE0 == 0) {
        fail:
            return -1;
        }
        D_L01_00222EE0 = D_L01_00222EE0 - 1;
        do {
            p = D_L01_00222EE0;
            D_L01_00222EE0 = p + 1;
            idx = p[1] & 0x7FFF;
            D_L01_00222EE4 = idx;
            D_L01_00222EE8 = D_L01_00222E14 + (idx << 8);
            if (p[1] < 0) {
                goto fail;
            }
        } while (start != D_L01_00222EE8);
    } else if (*D_L01_00222EE0 < 0) {
        goto fail;
    }
    do {
        p = D_L01_00222EE0;
        D_L01_00222EE0 = p + 1;
        idx = p[1] & 0x7FFF;
        D_L01_00222EE4 = idx;
        D_L01_00222EE8 = D_L01_00222E14 + (idx << 8);
        *out = D_L01_00222EE8;
        neg = (s8)D_L01_00222EE8[32] < 0;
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
    } while (*D_L01_00222EE0 >= 0);
    *out = 0;
    return -1;
}
