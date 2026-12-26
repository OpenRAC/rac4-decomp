#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 align_up_end(s32 arg0, s32 arg1, s32 arg2);
s32 func_L00_005DD598(s32, s32);
s32 D_0021E944 = 0;
s32 D_0021E954 = 0;
s32 moby_static_spawned_count = 0;
s32 moby_dynamic_slot_count = 0;
s32 moby_static_snapshot_size = 0;
extern s32 moby_static_begin;
extern u32 moby_static_end;
extern s32 moby_mission_begin;
extern s32 moby_mission_end;
extern s32 mission_moby_reserve_end;
extern u8 *moby_array;
extern u8 *moby_pool_end;
extern u8 *moby_array_last;
extern s32 D_0022247C;
extern s32 D_00222480;
extern s32 D_0023FF90[];

// Lay out the memory blocks after *top, sized from the configured counts, and advance *top past them.
void level_moby_memory_reserve(s32 *top) {
    s32 n = moby_static_spawned_count + D_0021E944;
    s32 m = moby_dynamic_slot_count + D_0021E954;
    s32 size = (n + m) << 8;
    u8 *base;
    u8 *second;

    *top += size;
    base = moby_array;
    second = base + (moby_static_spawned_count << 8);
    moby_static_begin = (s32)base;
    moby_static_end = (u32)second;
    moby_mission_begin = (s32)second;
    moby_mission_end = (s32)second;
    mission_moby_reserve_end = (s32)(second + (D_0021E944 << 8));
    moby_pool_end = base + (n << 8);
    moby_pool_end[0x20] = 0xFF;
    moby_array_last = moby_array + size - 0x100;
    moby_static_snapshot_size = moby_static_end - moby_static_begin;
    D_0023FF90[0] = *top;
    *top = align_up_end(moby_static_snapshot_size, 1, *top);
    D_00222480 = m * 4;
    D_0022247C = *top;
    *top = (*top + (m << 8) + 0x3F) & 0xFFFFFFC0u;
    *top = func_L00_005DD598(m, *top);
}
