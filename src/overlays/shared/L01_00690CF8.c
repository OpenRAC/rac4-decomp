#include "common.h"

extern void func_L00_006CB868(void *, s32);
extern s32 D_3660F8[];
extern s32 D_00220810;
extern u8 D_171B67[];

// Walks the ten slots at D_3660F8 and updates each record whose mode bits are set.
void func_L01_00690CF8(void) {
    s32 bits;
    s32 i;
    s32 k;
    u8 *p;
    s32 *r;
    s32 *q;

    bits = 0;
    i = 0;
    q = D_3660F8;
    p = (u8 *)*q;
    r = &D_00220810;
    do {
        ++q;
        if (p != 0) {
            if (((bits >> *(s32 *)(p + 0x2318)) & 1) != 0) {
                k = 2;
                if (((bits >> 2) & 1) != 0) {
                    k = 3;
                }
                if (((bits >> k) & 1) != 0) {
                    k = 1;
                }
                *r = k;
                *(s32 *)(p + 0x24B0) = k;
                D_171B67[i] = k;
                *(s32 *)(p + 0x2674) = k;
                func_L00_006CB868(p, k);
            }
            if (*(s32 *)(p + 0x2318) != 1) {
                bits |= 1 << *(s32 *)(p + 0x2318);
            }
        }
        ++i;
        ++r;
        p = (u8 *)*q;
    } while (i < 10);
}
