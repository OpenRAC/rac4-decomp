#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 flags;
} E_EEA0;
extern E_EEA0 D_001F87F0[];

s32 func_004BEEA0(u32 a0) {
    s32 r = 1;
    s32 i;
    switch (a0) {
    case 0:
        r = 1;
        break;
    case 1:
        r = 2;
        break;
    case 2:
        r = 3;
        break;
    case 3:
        r = 4;
        break;
    case 4:
        r = 5;
        break;
    }
    for (i = 0; i < 7; i++) {
        if (((D_001F87F0[i].flags & 0xFF) >> 1) & 1) {
            r = i;
        }
    }
    return r;
}
