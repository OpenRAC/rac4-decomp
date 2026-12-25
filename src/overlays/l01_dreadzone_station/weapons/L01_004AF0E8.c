#include "common.h"

typedef struct Type1 {
    u8 pad[0x29];
    u8 list[4];
} Type1;
extern Type1 D_00171B40;
extern u8 D_00171B69[];

/* Returns 1 if arg is already in the four-byte list at +0x29, else stores it in the first free slot (0 if none). */
s32 func_L01_004AF0E8(s32 arg) {
    s32 slot = -1;
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 v = D_00171B69[i];
        if (v == arg) {
            return 1;
        }
        if (v == 0) {
            slot = i;
            i = 4;
        }
    }
    if (slot != -1) {
        D_00171B40.list[slot] = arg;
        return 1;
    }
    return 0;
}
