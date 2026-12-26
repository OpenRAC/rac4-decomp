/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct { f32 x[4]; } __attribute__((aligned(16))) Quad;

typedef struct SpawnEntry {
    s16 class_id;
    s16 f2;
    s32 moby_index;
    u8 pad8[0x10];
    u8 *moby;
} SpawnEntry;

extern u8 *moby_array[];

extern s32 func_L00_005E6560(u8 *);
extern void spawn_wave_mark_entry_spawned(u8 *, SpawnEntry *);
extern void encounter_member_setup(u8 *, s32, SpawnEntry *, u8 *, u8 *);
extern s32 moby_list_add(u8 *, u8 *);
extern u8 *moby_list_take_stored(s32);
extern s32 zone_point_is_in_current_zone(u128 value);

/* Gets the moby of a wave entry: an existing one by index, or a newly spawned one of the entry's
   class (0x253B becomes 0x99C) placed at the position and rotation. Adds it to the squad,
   initializes it and updates the wave. */
u8 *spawn_wave_create_moby(u128 position, Quad rotation, SpawnEntry *entry, u8 *wave, u8 *squad) {
    u8 *moby;
    s32 class_id;

    
    if (entry->moby_index != -1) {
        moby = moby_array[0] + (entry->moby_index << 8);
        if (func_L00_005E6560(moby) == 0) {
            moby_list_add(squad + 0xD0, moby);
        }
    } else {
        class_id = entry->class_id;
        if (class_id == 0x253B) {
            class_id = 0x99C;
        }
        moby = moby_list_take_stored(class_id);
        if (moby != 0) {
        *(u128 *)(moby + 0x10) = position;
        *(Quad *)(moby + 0xF0) = rotation;
        if (zone_point_is_in_current_zone(position) != 0) {
            *(u16 *)(moby + 0x34) &= 0xFF7F;
        } else {
            *(u16 *)(moby + 0x34) |= 0x80;
        }
        entry->moby = moby;
        moby_list_add(squad + 0xD0, moby);
        }
    }
    if (moby != 0) {
        encounter_member_setup(moby, entry->moby_index != -1, entry, wave, squad);
        spawn_wave_mark_entry_spawned(wave, entry);
        *(u16 *)(wave + 0x1A2) = *(u16 *)(wave + 0x1A0);
    }
    return moby;
}
