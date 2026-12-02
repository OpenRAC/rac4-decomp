/* cflags: -fno-opt-stack */
/* Not matching yet. BYTES 4/228 (4 words differ).
 * Differing instruction offsets include 0x8, 0x3C, 0x88, 0xA0.
 * Reproduce with
 * python tools/check_func.py --version pal func_004FA700 nonmatching/pal/game/func_004FA700.c --diff
 */
#include "common.h"
extern u32 *D_00221F20;
void func_004F9FB0(u32 **cursor, s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);

/* Builds a packet via func_004F9FB0 after a 16-byte header and fills the header in. */
void func_004FA700(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    u32 *start;
    u32 *cur;
    u32 n;

    start = D_00221F20 + 4;
    cur = start;
    func_004F9FB0(&cur, arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    n = ((u32)cur - (u32)start) >> 4;
    D_00221F20[0] = n | 0x10000000;
    D_00221F20[1] = 0;
    D_00221F20[2] = 0;
    D_00221F20[3] = n | 0x50000000;
    D_00221F20 += (n << 2) + 4;
}
