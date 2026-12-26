#include "common.h"
#include "names/levels.h"

extern void offscreen_target_begin(s32, s32, s32, s32, s32);
extern void gs_draw_centered_strips(s32 x, s32 y);
extern void func_L00_00679210(s32, u64, s32);

/* Calls `offscreen_target_begin` with the two arguments and a buffer address that depends on their sum
   (capped at 16), then sets the GS test and alpha registers and calls `gs_draw_centered_strips` with 256
   by 256. */
void moby_preview_target_prepare(s32 arg0, s32 arg1, s32 arg2)
{
    s32 size_log2 = arg0 + arg1;
    if (size_log2 > 0x10) {
        size_log2 = 0x10;
    }
    offscreen_target_begin(arg0, arg1, ((0x400000 - (4 << size_log2)) >> 13) << 13, 1, arg2);
    func_L00_00679210(0x47, 0x30000, 0);
    func_L00_00679210(0x42, 0x8000000044ULL, 0);
    gs_draw_centered_strips(0x100, 0x100);
    func_L00_00679210(0x42, 0x8000000044ULL, 0);
}
