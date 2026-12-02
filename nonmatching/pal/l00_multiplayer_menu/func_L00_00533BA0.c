/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* SIZE 220/216. The selector and marker setup differs by one word in size. The fifth argument is the signed limit returned by the lookup.
 * Reproduce with tools/check_func.py --version pal func_L00_00533BA0 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00533BA0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00533BA0.c --diff. */
#include "common.h"

extern void func_L00_00533C78(u32, u32 *, s32 *, const u32 **);
extern s32 func_L00_00534458(u32 *, u32 *, u32 *, s32, s32, const u32 *);
extern s32 func_L00_00533D30(u32 *, u32 *, u32 *, s32, s32, const u32 *);
extern void func_00126E20(s32);

/* Select the code range and marker, apply its transforms and flush the caches. */
void func_L00_00533BA0(u32 *entry, u32 encodedSize, s32 operations, u32 selector)
{
    u32 length = encodedSize ^ (u32)operations;
    u32 reverse = selector & 1;
    u32 *marker;
    u32 offset;
    s32 limits;
    const u32 *entries;

    if (reverse) {
        marker = (u32 *)((u32)entry - length) - 5;
    } else {
        marker = entry - 5;
    }

    if (!reverse) {
        *marker = (u32)marker;
        func_L00_00533C78(selector >> 1, &offset, &limits, &entries);
        func_L00_00534458(entry, (u32 *)((u32)entry + length),
                          (u32 *)((u32)entry - offset), operations, limits, entries);
    } else {
        u32 *start;
        *marker = 0;
        func_L00_00533C78(selector >> 1, &offset, &limits, &entries);
        start = (u32 *)((u32)entry - length);
        func_L00_00533D30(start, entry, (u32 *)((u32)start - offset), operations, limits, entries);
    }

    func_00126E20(0);
    func_00126E20(2);
}
