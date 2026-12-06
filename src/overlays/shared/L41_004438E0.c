#include "common.h"

extern s32 func_L00_005E60A0(s32);
extern u8 *D_00222698;

// Pick a free slot from the owner's 0x84 bitmask near a random one, else retry random slots against +0x80, returning the slot index.
s32 func_L41_004438E0(u8 *arg0) {
    u8 *linked;
    u8 *entry;
    s32 a2 = 0;
    s32 found;
    s32 v1;
    s32 n;
    s32 s0;
    u32 mask;

    linked = *(u8 **)(arg0 + 0xAC);
    if (*(s32 *)(linked + 0x58) == -1) {
        goto done;
    }
    entry = D_00222698 + (*(s32 *)(linked + 0x58) * 0x30 + 0x20);
    if (*(s16 *)(entry + 0x12) < 2) {
        return 0;
    }
    a2 = func_L00_005E60A0(*(s16 *)(entry + 0x12));
    mask = *(u32 *)(linked + 0x84);
    if ((mask & (1 << a2)) == 0) {
        goto done;
    }
    found = 0;
    v1 = a2 + 1;
    n = *(s16 *)(entry + 0x12);
    while (v1 < n && !found) {
        if ((mask & (1 << v1)) == 0) {
            found = 1;
            a2 = v1;
        }
        v1++;
    }
    if (found) {
        return a2;
    }
    v1 = 0;
    while (v1 < a2 && !found) {
        if ((*(u32 *)(linked + 0x84) & (1 << v1)) == 0) {
            found = 1;
            a2 = v1;
        }
        v1++;
    }
    if (found) {
        return a2;
    }
    *(s32 *)(linked + 0x84) = 0;
    s0 = 4;
    while (*(s32 *)(linked + 0x80) == (*(s32 **)(entry + 0x20))[a2] && s0 > 0) {
        s0--;
        a2 = func_L00_005E60A0(*(s16 *)(entry + 0x12));
    }
done:
    return a2;
}
