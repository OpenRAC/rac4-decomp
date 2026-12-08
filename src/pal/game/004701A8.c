#include "common.h"

extern s32 D_00221550;
extern s32 D_00221554;
extern s32 D_00221560;
extern s32 D_00221564;
extern s32 D_00221568;
extern s32 D_0022156C;

/* Finds the slot of the object's block in the sorted table by binary search and marks it free. */
void func_004701A8(u8 *arg0) {
    s32 key;
    s32 lo;
    s32 hi;
    s32 mid;
    u8 *s;

    if (*(s32 *)(arg0 + 0x58) == 0 || *(u8 **)(arg0 + 0x24) == 0 || (*(u8 **)(arg0 + 0x24))[8] == 0) {
        return;
    }
    key = (*(s32 *)(arg0 + 0x58) - D_00221554) >> 6;
    lo = 0;
    hi = D_00221564;
    mid = (hi + lo) >> 1;
    while (1) {
        s = (u8 *)(mid * 8 + D_00221550);
        if (key < *(u16 *)(s + 4)) {
            hi = mid - 1;
        } else if (*(u16 *)(s + 4) < key) {
            lo = mid + 1;
        } else {
            break;
        }
        mid = (hi + lo) >> 1;
    }
    s[7] = 1;
    D_00221568++;
    D_00221560 += (*(u8 **)(arg0 + 0x24))[8];
    if (mid < D_0022156C) {
        D_0022156C = mid;
    }
}
