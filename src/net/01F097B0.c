/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern const char D_0019E470[];

s32 func_01F097B0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    s32 *p2 = (s32 *)(a0 + 0x8BA8);
    s32 *v1 = (s32 *)(a0 + 0x8B90);

    *(s32 *)(a0 + 0x8B84) = a3;
    *(s32 *)(a0 + 0x8B8C) = 0;
    *(s32 *)(a0 + 0x8B88) = t0;

    v1[1] = 0;
    v1[3] = 0;
    v1[4] = 0;
    v1[5] = -1;

    p2[1] = 0;
    p2[3] = 0;
    p2[4] = 0;
    p2[5] = -1;

    if (t0 == 0) {
        func_01F0C090(D_0019E470, 0x309);
    }
    return 1;
}
