#include "common.h"

extern s32 D_003DDAF0[];

s32 func_0054B140(void *obj, s32 n) {
    if ((u32)(n - 1) >= 8) {
        return 0;
    }
    return (((s16 *)obj)[0x2A / 2] & D_003DDAF0[n]) != 0;
}
