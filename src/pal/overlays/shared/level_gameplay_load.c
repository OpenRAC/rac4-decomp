#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 level_asset_pointers[];
extern u8 game_settings[];
extern u8 D_004C9208[];
extern s32 moby_group_lists[];
s32 D_0021E9C8 = 0;
s32 D_0021E9CC = 0;
s32 D_0021E9D0 = 0;
extern s32 moby_static_snapshot_size;
extern s32 D_0021E9F0;
extern s32 moby_static_begin;

void func_L00_005D4A40(void);
void level_settings_load(u8 *);
void level_messages_load(void *, void *);
void level_cameras_load(u8 *, s32 *);
void level_sounds_load(u8 *, s32 *);
void *libc_memset(void *, s32, unsigned int);
void moby_pool_init(u8 *, u8 *, s32 *);
void level_mobys_spawn(u8 *, s32 *, s32);
void level_moby_memory_reserve(s32 *);
void level_camera_vars_load(u8 *, u8 *, s32 *);
void level_sound_vars_load(u8 *, u8 *, s32 *);
void moby_pvars_load(u8 *, u8 *, s32 *, s32, s32);
s32 align_up_end(s32, s32, s32);
void pvar_remap_moby_indices(u8 *, u8 *, s32 *);
void pvar_relocate_pointers(u8 *, u8 *);
void func_L00_005BDCB8(u8 *, s32, s32);
void moby_groups_load(u8 *, s32 *, s32 *);
void pvar_shared_data_load(u8 *, u8 *, s32 *);
void level_grind_paths_load(u8 *, s32 *);
void func_L00_005D5D88(u8 *, s32 *);
void level_volume_pills_load(u8 *, s32 *);
void level_sound_occluders_load(u8 *, s32 *);
void level_volume_spheres_load(u8 *, s32 *);
void level_volume_cylinders_load(u8 *, s32 *);
void level_camera_volume_grid_load(u8 *, s32 *);
void particle_pool_reserve(s32 *);
void level_animators_load(u8 *, s32 *);
void func_L00_005AE320(void);
void func_L00_005BDDC8(s32, s32, s32);

static inline u8 *level(void) {
    return level_asset_pointers;
}

// Add PAL C for `level_gameplay_load`
s32 level_gameplay_load(u8 *h, s32 unused, s32 cur) {
    u8 buf[0x80];
    s32 pos;
    s32 aux;
    u8 *a;
    u8 *b;
    s32 i;
    s32 size;
    s32 end;

    pos = cur;
    aux = 0;
    a = h + *(s32 *)(h + 0x40);
    b = h + *(s32 *)(h + 0x44);
    func_L00_005D4A40();
    if (*(s32 *)(h + 0) != 0) {
        level_settings_load(h + *(s32 *)(h + 0));
    }
    *(s32 *)(level() + 0x80) = pos;
    if (*(s32 *)(h + 0xC) != 0) {
        if (game_settings[0xBD] == 0) {
            level_messages_load(h + *(s32 *)(h + 0x10), &pos);
        } else {
            level_messages_load(h + *(s32 *)((game_settings[0xBD] << 2) + h + 0xC), &pos);
        }
    }
    if (*(s32 *)(h + 0x4) != 0) {
        level_cameras_load(h + *(s32 *)(h + 0x4), &pos);
    }
    if (*(s32 *)(h + 0x8) != 0) {
        level_sounds_load(h + *(s32 *)(h + 0x8), &pos);
    }
    *(s32 *)(level() + 0x8C) = pos;
    if (*(s32 *)(h + 0x30) != 0) {
        libc_memset(buf, 0, 0x80);
        moby_pool_init(h + *(s32 *)(h + 0x30), buf, &pos);
        *(s32 *)(level() + 0x8C) = pos;
        level_mobys_spawn(h + *(s32 *)(h + 0x30), &aux, 0);
        level_moby_memory_reserve(&pos);
    }
    if (*(s32 *)(h + 0x40) != 0 && *(s32 *)(h + 0x44) != 0) {
        level_camera_vars_load(a, b, &pos);
        level_sound_vars_load(a, b, &pos);
        *(s32 *)(level() + 0x94) = pos;
        moby_pvars_load(a, b, &pos, 0, 0);
        size = pos;
        *(s32 *)(level() + 0x98) = size;
        end = size;
        size -= *(s32 *)(level() + 0x94);
        D_0021E9F0 = size;
        pos = align_up_end(size, 1, end);
    }
    if (*(s32 *)(h + 0x3C) != 0) {
        pvar_remap_moby_indices(h + *(s32 *)(h + 0x3C), a, &aux);
    }
    if (*(s32 *)(h + 0x48) != 0) {
        pvar_relocate_pointers(h + *(s32 *)(h + 0x48), a);
    }
    *(s32 *)(level() + 0x60) = pos;
    pos = align_up_end(D_0021E9C8, 0x10, pos);
    *(s32 *)(level() + 0x74) = pos;
    pos = align_up_end(D_0021E9CC, 0x10, pos);
    *(s32 *)(level() + 0x78) = pos;
    pos = align_up_end(D_0021E9D0, 0x10, pos);
    func_L00_005BDCB8(D_004C9208, 0, 0x110);
    if (*(s32 *)(h + 0x34) != 0) {
        moby_groups_load(h + *(s32 *)(h + 0x34), &pos, &aux);
    }
    for (i = 0; i < 0x110; i++) {
        if (moby_group_lists[i] != 0) {
            D_004C9208[i] = 1;
        }
    }
    if (*(s32 *)(h + 0x38) != 0) {
        pvar_shared_data_load(h + *(s32 *)(h + 0x38), a, &pos);
    }
    *(s32 *)(level() + 0x9C) = pos;
    if (*(s32 *)(h + 0x5C) != 0) {
        level_grind_paths_load(h + *(s32 *)(h + 0x5C), &pos);
    }
    if (*(s32 *)(h + 0x60) != 0) {
        func_L00_005D5D88(h + *(s32 *)(h + 0x60), &pos);
    }
    if (*(s32 *)(h + 0x58) != 0) {
        level_volume_pills_load(h + *(s32 *)(h + 0x58), &pos);
    }
    if (*(s32 *)(h + 0x4C) != 0) {
        level_sound_occluders_load(h + *(s32 *)(h + 0x4C), &pos);
    }
    if (*(s32 *)(h + 0x50) != 0) {
        level_volume_spheres_load(h + *(s32 *)(h + 0x50), &pos);
    }
    if (*(s32 *)(h + 0x54) != 0) {
        level_volume_cylinders_load(h + *(s32 *)(h + 0x54), &pos);
    }
    if (*(s32 *)(h + 0x6C) != 0) {
        level_camera_volume_grid_load(h + *(s32 *)(h + 0x6C), &pos);
    }
    particle_pool_reserve(&pos);
    if (h + (*(s32 *)(h + 0x74) << 7) != 0) {
        level_animators_load(h + *(s32 *)(h + 0x74), &pos);
    }
    func_L00_005AE320();
    func_L00_005BDDC8(*(s32 *)(level() + 0x90), moby_static_begin, moby_static_snapshot_size);
    func_L00_005BDDC8(*(s32 *)(level() + 0x98), *(s32 *)(level() + 0x94), D_0021E9F0);
    return pos;
}
