#include "common.h"

typedef struct {
    u8 pad[0xCC10];
    struct {
        s32 f0;
        s32 f4;
    } fCC10[0x80];
} Type1;

extern void func_L00_00696160(void);
extern s32 D_0023FF5C[];
extern u8 D_1711A8[];
extern Type1 D_1C2040[];

// Starts an operation when its state record is ready and optionally waits for completion.
s32 func_L00_00696490(s32 arg0, s32 arg1) {
    s32 ready = D_0023FF5C[0];
    if ((u32)arg0 < 0x80
        && D_1C2040[0].fCC10[arg0].f0 > 0
        && D_1C2040[0].fCC10[arg0].f4 > 0) {
        if (ready == 0) {
            return 0;
        }
        if (D_1711A8[0x12] != 0) {
            return 0;
        }
    } else {
        return 0;
    }
    *(s32 *)(D_1711A8 + 4) = arg0;
    D_1711A8[0x12] = 1;
    *(s32 *)(D_1711A8 + 0x24) = 1;
    *(s32 *)(D_1711A8 + 8) = 0;
    D_1711A8[0x10] = 0;
    D_1711A8[0x11] = 0;
    D_1711A8[0x13] = 0;
    D_1711A8[0x1B] = 0;
    if (arg1 == 0) {
        do {
            func_L00_00696160();
        } while (D_1711A8[0x12] != 0);
    }
    return 1;
}
