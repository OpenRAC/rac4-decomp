#include "common.h"

/* Binary-searches the sorted table for arg0's key, marks that entry used and bumps the table counters */
extern s32 D_221454;
extern u8 *D_221450;
extern s32 D_221460;
extern s32 D_221464;
extern s32 D_221468;
extern s32 D_22146C;

void func_0046F8C8(u8 *arg0)
{
    s32 temp_v1;
    u8 *p;
    s32 lo;
    s32 hi;
    s32 mid;
    s32 key;
    s32 v;
    u8 *entry;

    temp_v1 = *(s32 *)(arg0 + 0x58);
    if (temp_v1 != 0) {
        p = *(u8 **)(arg0 + 0x24);
        if (p != 0 && p[8] != 0) {
            lo = 0;
            hi = D_221464;
            key = (temp_v1 - D_221454) >> 6;
            mid = hi >> 1;
            for (;;) {
                entry = (u8 *)(mid * 8 + (u32)D_221450);
                v = *(u16 *)(entry + 4);
                if (key < v) {
                    hi = mid - 1;
                } else if (v < key) {
                    lo = mid + 1;
                } else {
                    break;
                }
                mid = (hi + lo) >> 1;
            }
            entry[7] = 1;
            D_221468 += 1;
            D_221460 += (*(u8 **)(arg0 + 0x24))[8];
            if (mid < D_22146C) {
                D_22146C = mid;
            }
        }
    }
}
