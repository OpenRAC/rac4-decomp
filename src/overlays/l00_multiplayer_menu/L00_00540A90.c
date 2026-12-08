/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void func_L00_0051A4D0(u8 *arg0, s32 arg1, s32 *arg2, u8 *arg3, s32 arg4);

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

typedef struct {
    Type1 *f0;
    s32 f4;
    s32 f8;
    u8 pad0C[0x4C - 0xC];
    u8 f4C[1];
} Type2;

/* C adapted from rac3-decomp func_L39_00504C80 */
/* Flushes the last block, validates its padding, and copies the unpadded bytes. */
s32 func_L00_00540A90(Type2 *arg0, u8 *arg1, s32 *arg2) {
    s32 i, n;
    s32 b;

    *arg2 = 0;
    b = ((s32 *)(*(s32 *)arg0))[1];
    if (b > 1) {
        if (arg0->f8 != b) {
            func_L00_004F84C8(6, 0x6F, 0x79, 0, 0);
            return 0;
        }
        func_L00_0051A4D0((u8 *)arg0, (s32)arg0->f4C, &n, arg0->f4C, 0);
        if (n != b) {
            return 0;
        }
        n = arg0->f4C[b - 1];
        if (n > b) {
            func_L00_004F84C8(6, 0x6F, 0x74, 0, 0);
            return 0;
        }
        for (i = 0; i < n; i++) {
            if (arg0->f4C[--b] != n) {
                func_L00_004F84C8(6, 0x6F, 0x74, 0, 0);
                return 0;
            }
        }
        n = arg0->f0->f4 - n;
        for (i = 0; i < n; i++) {
            arg1[i] = arg0->f4C[i];
        }
        *arg2 = n;
    } else {
        *arg2 = 0;
    }
    return 1;
}
