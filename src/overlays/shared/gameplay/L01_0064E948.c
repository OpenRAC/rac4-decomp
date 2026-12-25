#include "common.h"
#include "names/level_01.h"

extern s32 func_L01_0064E8F0(void *);
extern u8 *moby_array_short;
extern s32 D_222D60;
extern u16 *D_28BFE0[];

/* Check each eligible entry in the indexed list. */
s32 func_L01_0064E948(s32 index) {
    s32 byteIndex;
    u16 *p;
    if (index == -1) goto success;
    if (index == 0xFF) return 1;
    byteIndex = index & 0xFF;
    p = D_28BFE0[index];
    if (byteIndex == 0xFF || D_222D60 < index) goto success;
    while (p != 0) {
        u8 *e = moby_array_short + ((*p & 0x7FFF) << 8);
        if (e == 0) goto success;
        if (func_L01_0064E8F0(e) == 0) return 0;
        p++;
        if (byteIndex == 0xFF) goto success;
        if (D_222D60 < index) goto success;
        if (p == 0) goto success;
        if ((s16)p[-1] >= 0) continue;
        if (p == D_28BFE0[index]) continue;
        break;
    }
success:
    return 1;
}
