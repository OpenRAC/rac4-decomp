#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern u32 level_splines[];

/* Looks up a table entry whose index is read through arg0's pointer field, offset by 4 when the flag byte equals 3. */
s32 control_boss_get_target_spline(void *arg0) {
    s32 *p;
    s32 ofs;
    s32 *base;
    ofs = (*(u8 *)((u8 *)arg0 + 0x69) != 3) ? 0 : 4;
    p = (s32 *)*(u32 *)((u8 *)arg0 + 0xAC);
    base = level_splines;
    p = (s32 *)((u8 *)p + 0x20C);
    p = (s32 *)((u8 *)p + ofs);
    return base[*(s32 *)p];
}
