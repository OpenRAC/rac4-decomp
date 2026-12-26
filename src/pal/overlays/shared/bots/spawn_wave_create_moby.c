/* cflags: -mno-split-addresses */
#include "pal/spawn_slot.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 *moby_array[];

extern s32 moby_is_dead_or_excluded_pal(u8 *);
extern void spawn_wave_mark_entry_spawned(u8 *, SpawnSlot *);
extern void encounter_member_setup(u8 *, s32, SpawnSlot *, u8 *, u8 *);
extern s32 moby_list_add(u8 *, u8 *);
extern u8 *moby_list_take_stored(s32);
extern s32 zone_point_is_in_current_zone(vu0_q value);

// PAL version of func_L01_0056C6C0: spawn (or reuse) the object of a spawn point; the
// count copied from +0x1A0 to +0x1A2 is converted to 50 Hz ((n * 5 + 2) / 6).
u8 *spawn_wave_create_moby(vu0_q position, SpawnRotation rotation, SpawnSlot *entry, u8 *wave, u8 *squad) {
    u8 *moby;
    s32 class_id;

    if (entry->f4 != -1) {
        moby = moby_array[0] + (entry->f4 << 8);
        if (moby_is_dead_or_excluded_pal(moby) == 0) {
            moby_list_add(squad + 0xD0, moby);
        }
    } else {
        class_id = entry->f0;
        if (class_id == 0x253B) {
            class_id = 0x99C;
        }
        moby = moby_list_take_stored(class_id);
        if (moby != 0) {
        *(vu0_q *)(moby + 0x10) = position;
        *(SpawnRotation *)(moby + 0xF0) = rotation;
        if (zone_point_is_in_current_zone(position) != 0) {
            *(u16 *)(moby + 0x34) &= 0xFF7F;
        } else {
            *(u16 *)(moby + 0x34) |= 0x80;
        }
        entry->f18 = moby;
        moby_list_add(squad + 0xD0, moby);
        }
    }
    if (moby != 0) {
        encounter_member_setup(moby, entry->f4 != -1, entry, wave, squad);
        spawn_wave_mark_entry_spawned(wave, entry);
        *(u16 *)(wave + 0x1A2) = (*(s16 *)(wave + 0x1A0) * 5 + 2) / 6;
    }
    return moby;
}
