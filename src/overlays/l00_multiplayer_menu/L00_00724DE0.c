/* cflags: @ee29 -O2 -G8 -mno-split-addresses */
#include "common.h"

extern u8 *D_00220D14;
extern u8 *D_002233A4[];

static inline u8 *ready(u8 *base) {
    u8 *obj = *(u8 **)(base + 0x108);
    u8 *sel = 0;
    if (obj != 0) {
        if (obj[0xA8] == 1) {
            sel = obj;
        }
    }
    return sel;
}

/* Sets state 7 (or 5 when the table entry is free) at +0x11C when the object at +0x108 is not ready. */
s32 func_L00_00724DE0(void) {
    u8 *table = *(u8 **)(D_002233A4[0] + 0x3C);
    u8 *menu = D_00220D14;

    if (*(s32 *)table == -1) {
        if (ready(menu) == 0) {
            *(s32 *)(menu + 0x11C) = 7;
        }
        return 1;
    }
    if (table[0x30] == 0) {
        if (ready(menu) == 0) {
            *(s32 *)(menu + 0x11C) = 5;
        }
        return 1;
    }
    return 0;
}
