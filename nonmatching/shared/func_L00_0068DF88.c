/* cflags: -mno-split-addresses */
/*
 * SIZE ours 496 / disc 564. Repeated packet-header load/store sequences and the addressable stack cursor use different registers.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0068DF88 nonmatching/shared/func_L00_0068DF88.c --diff
 */
#include "common.h"

extern s32 D_0021DED4, D_0021DED8;
s32 D_00220300 = 0;
u32 *D_00222EE0 = 0;

extern void func_L00_0068A708(u32 **, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_0068A9B8(u32 **, s32, s32, s32, s32, s32, s32, s32, s32);

/* Emit three passes into consecutive packets. */
void func_L00_0068DF88(void) {
    s32 width = D_0021DED4;
    s32 height = D_0021DED8;
    u32 *base = D_00222EE0 + 4;
    u32 *write = base;
    u32 count;
    func_L00_0068A708(&write, width, height, width >> 6, 0, 0,
                     (width + 1) << 4, (height + 1) << 4);
    count = (u32)((u8 *)write - (u8 *)base) >> 4;
    D_00222EE0[0] = 0x10000000 | count;
    D_00222EE0[1] = 0;
    D_00222EE0[2] = 0;
    D_00222EE0[3] = 0x50000000 | count;
    D_00222EE0 += count * 4 + 4;
    base = D_00222EE0 + 4;
    write = base;
    width = D_0021DED4;
    height = D_0021DED8;
    func_L00_0068A9B8(&write, width, height, width >> 6, 0, 0,
                     (width + 1) << 4, (height + 1) << 4, 0xFFFFFF - D_00220300);
    count = (u32)((u8 *)write - (u8 *)base) >> 4;
    D_00222EE0[0] = 0x10000000 | count;
    D_00222EE0[1] = 0;
    D_00222EE0[2] = 0;
    D_00222EE0[3] = 0x50000000 | count;
    D_00222EE0 += count * 4 + 4;
    base = D_00222EE0 + 4;
    write = base;
    width = D_0021DED4;
    height = D_0021DED8;
    func_L00_0068A708(&write, width, height, width >> 6, 0, 0,
                     (width + 1) << 4, (height + 1) << 4);
    count = (u32)((u8 *)write - (u8 *)base) >> 4;
    D_00222EE0[0] = 0x10000000 | count;
    D_00222EE0[1] = 0;
    D_00222EE0[2] = 0;
    D_00222EE0[3] = 0x50000000 | count;
    D_00222EE0 += count * 4 + 4;
}

