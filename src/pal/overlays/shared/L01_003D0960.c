#include "common.h"

typedef struct {
    u16 f0;
    u8 _p2[0xA];
} Entry_1F1480;

extern Entry_1F1480 D_001F1480[];

s32 func_L01_003D0960(u8 *arg0) {
    s32 *p;
    s32 i;

    p = (s32 *)(*(u8 **)(arg0 + 0xAC) + 0x50);
    for (i = 0; i < 4; i++, p++) {
        if (*p != -1 && D_001F1480[*p].f0 == 0) {
            return 0;
        }
    }
    return 1;
}
