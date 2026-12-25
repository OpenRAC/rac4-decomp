#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Type1;

typedef struct {
    u8 f0;
    u8 f1;
} Type2;

extern s32 func_004D8260(void);

extern Type2 D_0021DE1C;
extern u8 D_1F87F0[];
extern Type1 D_31FF90[];

/* Updates leaderboard scores and flags in D_31FF90 from func_004D8260 and D_1F87F0 state. */
void func_004D7EE0(void) {
    s32 v;
    s32 flags;

    v = func_004D8260();
    D_31FF90[7].f4 += v * 0x6E;
    D_31FF90[10].f4 += v * 0x21C;
    D_31FF90[11].f4 += v * 0x3CA;
    if (D_1F87F0[0x11D] == 0) {
        D_31FF90[6].f4 += v * 0x12C;
    } else {
        D_31FF90[6].f8 = 1;
        D_31FF90[6].f4 += D_0021DE1C.f0 * 0x12C;
    }
    if (D_1F87F0[0x1D1] == 0) {
        D_31FF90[3].f4 += v * 0x190;
    } else {
        D_31FF90[3].f8 = 1;
        D_31FF90[3].f4 += D_0021DE1C.f1 * 0x190;
    }
    if (D_1F87F0[0x1DD] == 0) {
        D_31FF90[0].f4 += v * 0x1F4;
    } else {
        D_31FF90[0].f8 = 1;
        D_31FF90[0].f4 += D_0021DE1C.f1 * 0x1F4;
    }
    flags = D_1F87F0[0xF10];
    if ((flags >> 3) & 1) {
        D_31FF90[8].f8 = 1;
    }
}
