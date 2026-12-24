#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Entry00270040;

extern s32 D_0021EDC4;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_0021EEB4;
extern u8 *D_003367B8[];
extern Entry00270040 D_00270040[];

s32 D_0021DDB4 __attribute__((weak)) = 0;
s32 D_0021F2E8 __attribute__((weak)) = 0;
s32 D_0021F2EC __attribute__((weak)) = 0;
s32 D_0021F2F0 __attribute__((weak)) = 0;
s32 D_0021F2F4 __attribute__((weak)) = 0;

s32 func_0047F768(s32 arg0, s32 arg1) {
    s32 ret;
    s32 i;
    u8 *player;

    ret = 0;
    if (D_0021EDC4 != -2) {
        ret = 1;
    }
    if (D_0021F2F4 == 0) {
        ret = 1;
    }
    for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
        if (player != NULL) {
            if (D_0021DDB4 == 4 || D_0021DDB4 == -1) {
                continue;
            }
            if (*(f32 *)(player + 0x2E20) != 0.0f) {
                continue;
            }
            if (D_0021DDB4 == 3) {
                continue;
            }
            if (D_0021EDD4 == 0 && D_0021EDD8 == 1 && D_0021EEB4 != 0) {
                continue;
            }
            ret = -1;
        }
    }
    if (ret == 0) {
        s32 idx = D_0021F2F4 - 1;
        D_0021F2E8 = arg0;
        D_0021F2EC = arg1;
        D_0021F2F4 = idx;
        D_0021F2F0 = 0;
        D_0021EDC4 = *(s32 *)((u8 *)D_00270040 + idx * 12);
    }
    return ret;
}
