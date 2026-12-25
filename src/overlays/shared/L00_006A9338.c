#include "common.h"

typedef struct {
    u8 pad0[0x160A];
    s16 limit;
    s16 perPlayer;
    s16 perPlayerSingle;
    s16 pad1610;
    s16 common[9];
    s16 option[4];
    s16 stage[12];
    s16 mode[4];
} Costs;

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    u8 pad4[0x38];
    s32 f3C;
} Options;

typedef struct {
    u8 pad0[0x1A8];
    u8 f1A8;
    u8 f1A9;
} Settings;

extern Settings *D_0021DFE8;
extern Options *D_0021DFF0;
extern s32 *D_0021DDA4;
extern s32 D_0021DE10;
extern Costs D_00172160;
s32 D_0021DF60 = 60;

/* Adds up what the current game settings cost and picks the frame time: 30 when the sum is over the limit, else 60. */
void func_L00_006A9338(void) {
    s32 count = D_0021DFE8->f1A8;
    s32 mode = D_0021DFE8->f1A9;
    s32 cost = count * D_00172160.perPlayer;
    s32 i;

    cost += D_00172160.mode[mode];
    if (mode == 0) {
        cost += count * D_00172160.perPlayerSingle;
    }
    for (i = 0; i < 9; i++) {
        if (D_0021DFF0->f3C & 1) {
            cost += D_00172160.common[i];
        }
    }
    if (D_0021DFF0->f2) {
        cost += D_00172160.option[0];
    }
    if (D_0021DFF0->f0) {
        cost += D_00172160.option[1];
    }
    if (D_0021DFF0->f1) {
        cost += D_00172160.option[2];
    }
    if (D_0021DFF0->f3) {
        cost += D_00172160.option[3];
    }
    if (D_0021DE10 >= 41 && D_0021DE10 < 60) {
        cost += D_00172160.stage[D_0021DE10 - 40];
    }
    if (cost > D_00172160.limit || *D_0021DDA4 >= 2) {
        D_0021DF60 = 30;
    } else {
        D_0021DF60 = 60;
    }
}
