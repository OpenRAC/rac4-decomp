/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_L00_00534888(void *a, u8 **pp);
extern void func_L00_00535E08(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 func_L00_00535FB0(s32 arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 f0;
    s32 f4;
    u8 *f8;
} Type1;

/* Computes the encoded size and optionally writes the tagged payload to the cursor. */
s32 func_L00_00545EA8(Type1 *arg0, u8 **arg1, s32 arg2, s32 arg3) {
    u8 *cur;
    s32 length;
    s32 size;

    if (arg0 == NULL) {
        return 0;
    }
    if (arg2 == 3) {
        return func_L00_00534888(arg0, arg1);
    }
    length = arg0->f0;
    size = func_L00_00535FB0(0, length, arg2);
    if (arg1 == NULL) {
        return size;
    }
    cur = *arg1;
    func_L00_00535E08(&cur, (u32)(arg2 - 0x10) < 2, length, arg2, arg3);
    func_0011A370(cur, arg0->f8, arg0->f0);
    *arg1 = (cur += arg0->f0);
    return size;
}
