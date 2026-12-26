#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

s32 D_0021E9C4 = 0;
s32 D_0021E9D4 = 0;
s32 moby_static_spawned_count = 0;
s32 moby_dynamic_slot_count = 0;
s32 moby_static_snapshot_size = 0;
extern u8 *moby_static_begin;
extern u8 *moby_static_end;
extern u8 *moby_mission_begin;
extern u8 *moby_mission_end;
extern u8 *mission_moby_reserve_end;
extern u8 *moby_array;
extern u8 *D_0022256C;
extern u8 *moby_array_last;
extern s32 D_0022257C;
extern s32 D_00222580;
extern u8 level_asset_pointers[];

s32 align_up_end(s32, s32, s32);
s32 moby_vars_pool_init(s32, s32);

/* Reserves the four 0x100-byte pools after *pos, sets their start pointers, then aligns *pos twice. */
void level_moby_memory_reserve(s32 *pos) {
    s32 n = moby_static_spawned_count + D_0021E9C4;
    s32 m = moby_dynamic_slot_count + D_0021E9D4;

    *pos += (n + m) << 8;
    moby_static_begin = moby_array;
    moby_static_end = moby_array + (moby_static_spawned_count << 8);
    D_0022256C = moby_array + (n << 8);
    moby_mission_begin = moby_static_end;
    moby_mission_end = moby_static_end;
    mission_moby_reserve_end = moby_static_end + (D_0021E9C4 << 8);
    D_0022256C[0x20] = 0xFF;
    moby_array_last = moby_array + ((n + m) << 8) - 0x100;
    moby_static_snapshot_size = moby_static_end - moby_static_begin;
    *(s32 *)(level_asset_pointers + 0x90) = *pos;
    *pos = align_up_end(moby_static_snapshot_size, 1, *pos);
    D_00222580 = m << 2;
    D_0022257C = *pos;
    *pos = (*pos + (m << 8) + 0x3F) & 0xFFFFFFC0;
    *pos = moby_vars_pool_init(m, *pos);
}
