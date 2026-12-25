#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 align_up_end(s32 arg0, s32 arg1, s32 arg2);
s32 func_L00_005DD598(s32, s32);
s32 D_0021E944 = 0;
s32 D_0021E954 = 0;
s32 D_0021E958 = 0;
s32 D_0021E960 = 0;
s32 D_0021E96C = 0;
extern s32 D_0021EA80;
extern u32 D_0021EA84;
extern s32 D_0021EA88;
extern s32 D_0021EA8C;
extern s32 D_0021EA90;
extern u8 *moby_array;
extern u8 *moby_pool_end;
extern u8 *D_00222470;
extern s32 D_0022247C;
extern s32 D_00222480;
extern s32 D_0023FF90[];

// Lay out the memory blocks after *top, sized from the configured counts, and advance *top past them.
void func_L00_005D2F20(s32 *top) {
    s32 n = D_0021E958 + D_0021E944;
    s32 m = D_0021E960 + D_0021E954;
    s32 size = (n + m) << 8;
    u8 *base;
    u8 *second;

    *top += size;
    base = moby_array;
    second = base + (D_0021E958 << 8);
    D_0021EA80 = (s32)base;
    D_0021EA84 = (u32)second;
    D_0021EA88 = (s32)second;
    D_0021EA8C = (s32)second;
    D_0021EA90 = (s32)(second + (D_0021E944 << 8));
    moby_pool_end = base + (n << 8);
    moby_pool_end[0x20] = 0xFF;
    D_00222470 = moby_array + size - 0x100;
    D_0021E96C = D_0021EA84 - D_0021EA80;
    D_0023FF90[0] = *top;
    *top = align_up_end(D_0021E96C, 1, *top);
    D_00222480 = m * 4;
    D_0022247C = *top;
    *top = (*top + (m << 8) + 0x3F) & 0xFFFFFFC0u;
    *top = func_L00_005DD598(m, *top);
}
