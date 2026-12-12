/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EE0648(s32, s32, void *, s32);
extern void func_0011EAA0(void *, s32, void *);
extern s32 func_0011A2DC(void *, void *, s32);
extern char D_00199F28[];
extern char D_0019A2B0[];

s32 func_01EE03B8(void *ctx, u8 *record, u32 length)
{
    u8 buf[0x24];
    u8 r = func_01EE0648((s32)ctx, 0, buf, 0x24);
    if (r != length) {
        func_0011EAA0(D_00199F28, 0x423, D_0019A2B0);
    }
    return func_0011A2DC(record, buf, r | length);
}
