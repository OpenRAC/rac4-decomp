#include "common.h"

extern void *func_0054A998(s32 arg0);
extern s32 func_0054AA58(s32 arg0);
extern s32 func_0054AAD8(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern unsigned int D_00171C08[];
extern s32 D_0021DE10;
extern s16 D_1DFC4A[];
extern u8 D_1F87F0[];

/* Scans the records of the current block for the entry the level's flags point at, updating D_00171C08. */
s32 func_0046AC80(void) {
    s32 s0;
    s32 s2;
    s32 n1;
    s32 n3;
    s32 s3;
    u8 *e;
    u8 *h;
    u8 *g;
    s32 f;

    if (D_0021DE10 == 1) {
        goto L_ACC4;
    }
    if (D_0021DE10 != 0x15) {
        goto L_AF70;
    }
L_ACC4:
    if (D_1DFC4A[0] == 0) {
        goto L_AF70;
    }
    h = (u8 *)(((D_0021DE10 - 1) % 20) * 0x304 + (s32)D_1F87F0);
    if (h[0x69] == 0) {
        goto L_AF70;
    }
    s3 = -1;
    s0 = 0;
    n1 = func_0054AA58(func_0054AAD8(D_0021DE10));
    if (n1 > 0) {
        do {
            if (((s32 *)func_0054A998(func_0054AB08(D_0021DE10, s0)))[5] == 0) {
                e = (u8 *)(((D_0021DE10 - 1) % 20) * 0x304 + s0 * 0xC + (s32)D_1F87F0);
                f = e[8];
                if ((f >> 1) & 1) {
                    s3 = (e[9] == 0) ? s0 : s3;
                }
            }
            s0 += 1;
        } while (s0 < n1);
    }
    if (s3 == 0x29) {
        goto L_ADC4;
    }
    if (s3 == 0x2B) {
        goto L_AE10;
    }
    if (s3 != 0x2C) {
        goto L_AEE8;
    }
L_ADC4:
    if (s3 == 0x2B) {
        goto L_AE10;
    }
    if (s3 >= 0x2C) {
        goto L_ADE8;
    }
    if (s3 == 0x29) {
        goto L_ADF8;
    }
    goto L_AEA8;
L_ADE8:
    if (s3 == 0x2C) {
        goto L_AE58;
    }
    goto L_AEA8;
L_ADF8:
    D_00171C08[4] = D_00171C08[4] | 0x4002;
    goto L_AE9C;
L_AE10:
    D_00171C08[4] = (D_00171C08[4] & 0xFFFEFFFF) | 0x10004;
    D_00171C08[3] = (D_00171C08[3] & 0xFBFFFFFF) | 0x04000000;
    goto L_AE9C;
L_AE58:
    D_00171C08[4] = (D_00171C08[4] & 0xFFFDFFFF) | 0x20080;
    D_00171C08[0] = (D_00171C08[0] & 0xFFF7FFFF) | 0x80000;
L_AE9C:
L_AEA8:
    e = (u8 *)(s3 * 0xC + ((D_0021DE10 - 1) % 20) * 0x304 + (s32)D_1F87F0);
    if (e[9] < 0xFF) {
        e[9] += 1;
    }
L_AEE8:
    s2 = 0;
    s0 = 0;
    do {
        g = (u8 *)(((D_0021DE10 - 1) % 20) * 0x304 + s0 * 0xC + (s32)D_1F87F0);
        f = g[8];
        if ((f >> 1) & 1) {
            s2 = (((s32 *)func_0054A998(func_0054AB08(1, s0)))[5] == 0) ? s0 : s2;
        }
        s0 += 1;
    } while (s0 < 8);
    return s2;
L_AF70:
    s0 = 0;
    n3 = func_0054AA58(func_0054AAD8(D_0021DE10));
    if (n3 > 0) {
        do {
            if (((s32 *)func_0054A998(func_0054AB08(D_0021DE10, s0)))[5] == 0) {
                e = (u8 *)(((D_0021DE10 - 1) % 20) * 0x304 + s0 * 0xC + (s32)D_1F87F0);
                f = e[8];
                if ((f >> 1) & 1) {
                    if (e[9] == 0) {
                        return s0;
                    }
                }
            }
            s0 += 1;
        } while (s0 < n3);
    }
    return -1;
}
