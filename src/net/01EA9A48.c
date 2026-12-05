/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_001681B0[];
extern void func_01EA9C80();

// Regenerates the Mersenne Twister state in place: 624 words, with the index at word 625.
void func_01EA9A48(void) {
    u32 *dst = (u32 *)D_001681B0;
    u32 *src = dst + 397;
    u32 *nxt = dst + 2;
    u32 a3;
    u32 a2;
    s32 cnt;

    if (D_001681B0[625] >= 0x271) {
        func_01EA9C80(0x3579ABCD);
    }
    D_001681B0[625] = 0;
    a3 = dst[0];
    a2 = dst[1];
    cnt = 0xE3;
    do {
        u32 t = *src++ ^ (((a3 & 0x80000000) | (a2 & 0x7FFFFFFF)) >> 1);
        cnt--;
        *dst++ = (a2 & 1) ? (t ^ 0x9908B0DF) : t;
        a3 = a2;
        a2 = *nxt++;
    } while (cnt != 0);
    src = (u32 *)D_001681B0;
    cnt = 0x18C;
    do {
        u32 t = *src++ ^ (((a3 & 0x80000000) | (a2 & 0x7FFFFFFF)) >> 1);
        cnt--;
        *dst++ = (a2 & 1) ? (t ^ 0x9908B0DF) : t;
        a3 = a2;
        a2 = *nxt++;
    } while (cnt != 0);
    a2 = D_001681B0[0];
    {
    u32 t = *src ^ (((a3 & 0x80000000) | (a2 & 0x7FFFFFFF)) >> 1);
    if (a2 & 1) {
        t ^= 0x9908B0DF;
    }
    *dst = t;
    }
}
