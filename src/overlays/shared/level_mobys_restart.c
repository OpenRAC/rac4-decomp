#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xDF];
} Moby;

typedef struct {
    s32 current_group_index;
    s32 pending_group_index;
    u8 pad8[0xF];
    u8 mobys_spawned;
    u8 classes_registered;
    u8 mobys_pending;
    u8 classes_pending;
    u8 pad1B;
    s32 active_buffer;
    s32 standby_buffer;
} LevelAssetLoad;

typedef struct {
    u8 pad0[0x5C];
    u8 *gameplay_data;
    s32 f60;
    u8 pad64[0x10];
    s32 f74;
    s32 f78;
} MemoryLayout;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} CollHit;

extern LevelAssetLoad level_asset_load;
extern MemoryLayout level_asset_pointers;
extern CollHit collision_hit;
extern Moby *moby_array;
extern Moby *moby_pool_end;
extern Moby *moby_array_last;
extern Moby *moby_mission_end;
extern s32 moby_mission_begin;
extern u8 coll_object_grid[];
extern u8 D_00269CE0[];
extern u8 D_004C8F48[];
extern s32 moby_group_lists[];
extern void level_asset_classes_unregister(void);
extern void level_asset_classes_register(void *);
extern void moby_delete(void *);
extern void anim_layer_pool_clear(void);
extern void joint_pool_init(void);
extern void mem_clear_quadword_pairs(void *, s32);
extern void level_mobys_spawn(void *, s32 *, s32);
extern void moby_pvars_load(void *, void *, s32 *, s32, Moby *);
extern void pvar_remap_moby_indices(void *, void *, s32 *);
extern void pvar_relocate_pointers(void *, void *);
extern void moby_groups_load(void *, s32 *, s32 *);
extern void pvar_shared_data_load(void *, void *, s32 *);

/* Restarts the level's objects: clears the pending load, drops the mobys that do not persist, and builds the level's tables again. */
void level_mobys_restart(s32 clear) {
    u8 *data = level_asset_pointers.gameplay_data;
    s32 sp0;
    s32 sp4;
    u8 *first;
    u8 *second;
    Moby *moby;
    s32 swap;
    LevelAssetLoad *load;
    s32 i;

    sp4 = 0;
    sp0 = 0;
    first = data + *(s32 *)(data + 0x14);
    second = data + *(s32 *)(data + 0x18);
    if (level_asset_load.current_group_index >= 0 && level_asset_load.classes_registered != 0) {
        level_asset_classes_unregister();
    }
    load = &level_asset_load;
    swap = load->standby_buffer;
    load->standby_buffer = load->active_buffer;
    load->mobys_spawned = 0;
    load->active_buffer = swap;
    if (load->classes_pending != 0) {
        load->classes_pending = 0;
        load->classes_registered = 1;
        level_asset_classes_register((void *)load->active_buffer);
    }
    if (clear != 0) {
        for (moby = moby_array; moby < moby_mission_end; moby++) {
            if (!(moby->state & 0x80)) {
                moby_delete(moby);
            }
        }
        for (moby = moby_pool_end; moby->state != 0xFF; moby++) {
            if (!(moby->state & 0x80)) {
                moby_delete(moby);
            }
        }
        anim_layer_pool_clear();
        joint_pool_init();
        collision_hit.f10 = 0;
        collision_hit.f14 = 0;
        mem_clear_quadword_pairs(coll_object_grid, 0x1C000);
        mem_clear_quadword_pairs(D_00269CE0, 0xC0);
    }
    level_asset_load.mobys_spawned = 0;
    if (level_asset_load.mobys_pending != 0) {
        level_asset_load.mobys_pending = 0;
        level_asset_load.mobys_spawned = 1;
        level_mobys_spawn(data + *(s32 *)(data + 4), &sp0, 1);
    }
    moby_mission_end = (Moby *)(moby_mission_begin + (*(s32 *)(data + *(s32 *)(data + 4)) << 8));
    mem_clear_quadword_pairs(moby_mission_end, (u8 *)moby_array_last - (u8 *)moby_mission_end);
    moby_mission_end->state = 0xFF;
    for (moby = moby_mission_end; moby < moby_array_last; moby++) {
        if (!(moby->state & 0x80)) {
            moby->state = 0xFE;
        }
    }
    sp4 = level_asset_pointers.f60;
    moby_pvars_load(first, second, &sp4, moby_mission_begin, moby_mission_end);
    pvar_remap_moby_indices(data + *(s32 *)(data + 0x10), first, &sp0);
    pvar_relocate_pointers(data + *(s32 *)(data + 0x1C), first);
    sp4 = level_asset_pointers.f74;
    for (i = 0; i < 0x110; i++) {
        if (D_004C8F48[i] == 0) {
            moby_group_lists[i] = 0;
        }
    }
    moby_groups_load(data + *(s32 *)(data + 8), &sp4, &sp0);
    sp4 = level_asset_pointers.f78;
    pvar_shared_data_load(data + *(s32 *)(data + 0xC), first, &sp4);
    level_asset_load.current_group_index = level_asset_load.pending_group_index;
    level_asset_load.pending_group_index = -1;
}
