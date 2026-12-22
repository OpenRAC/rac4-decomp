/* cflags: -fno-cse-skip-blocks */
#include "common.h"

f32 D_00220970 __attribute__((weak)) = 0.0f;

void func_004F5028(s32 frame, s32 count, s32 fadeIn, s32 fadeOut) {
    count--;
    if (frame <= 0 || frame >= count) {
        D_00220970 = 0.0f;
    } else if (frame <= fadeIn) {
        D_00220970 = (f32)frame / (f32)fadeIn;
    } else if (frame > count - fadeOut) {
        D_00220970 = (f32)(count - frame) / (f32)fadeOut;
    } else {
        D_00220970 = 1.0f;
    }
    D_00220970 = 1.0f - D_00220970;
}
