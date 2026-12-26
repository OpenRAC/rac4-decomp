#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef void Type1;

extern void libc_memset(void *, s32, s32);
void func_005D39D8(void *, s32 *);
void func_005D3AA0(void *, s32 *);
void func_L00_005AD338(void);
extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_L00_005BCBF0(void *, void *, s32);
extern s32 align_up_end(s32 arg0, s32 arg1, s32 arg2);
void func_L00_005D2398(void);
void level_settings_load(void *);
extern void level_messages_load(s32 *arg0, s32 *arg1);
void level_cameras_load(void *, s32 *);
void level_sounds_load(void *, s32 *);
void moby_pool_init(void *, void *, s32 *);
void level_mobys_spawn(void *, s32 *, s32);
void level_moby_memory_reserve(s32 *);
void level_camera_vars_load(void *, void *, s32 *);
void level_sound_vars_load(void *, void *, s32 *);
extern void moby_pvars_load(s32 *base, s32 arg1, s32 *position, Type1 *start, Type1 *end);
extern void pvar_remap_moby_indices(s32 *arg0, u8 *arg1, s32 *arg2);
extern void pvar_relocate_pointers(s32 *arg0, u8 *arg1);
void moby_groups_load(void *, s32 *, s32 *);
extern void pvar_shared_data_load(s32 *p, s32 arg1, s32 *position);
void level_grind_paths_load(void *, s32 *);
void func_L00_005D36E0(void *, s32 *);
void level_volume_pills_load(void *, s32 *);
void level_sound_occluders_load(void *, s32 *);
void level_camera_volume_grid_load(void *, s32 *);
void particle_pool_reserve(s32 *);
void level_animators_load(void *, s32 *);
extern u8 level_asset_pointers[];
extern s32 moby_group_lists[];
extern u8 D_004C8F48[];
extern s32 moby_static_begin;
extern u8 language_setting[];
s32 D_0021E948 = 0;
s32 D_0021E94C = 0;
s32 D_0021E950 = 0;
extern s32 moby_static_snapshot_size;
extern s32 moby_pvar_snapshot_size;

/* Loads a level's gameplay data block: runs each section's loader, placing results at the
   allocation position (mobys, pvars, groups and tables), applies the fixups and returns the new
   end of the allocation. */
s32 level_gameplay_load(void *gameplay, s32 arg1, s32 arena_start) {
    u8 sp[0x80];
    s32 arena_pos;
    s32 index_map;
    s32 *p80;
    u8 *g1;
    u8 *g2;
    u8 *g3;
    u8 *pvar_data;
    u8 *pvar_table;
    u8 *header;
    s32 var_a1;
    s32 *var_a2;
    s32 t;
    s32 r;
    s32 v;

    header = (u8 *)gameplay;
    arena_pos = arena_start;
    pvar_table = header + *(s32 *)(header + 0x40);
    index_map = 0;
    pvar_data = header + *(s32 *)(header + 0x44);
    func_L00_005D2398();
    if (*(s32 *)header != 0) {
        level_settings_load(header + *(s32 *)header);
    }
    g1 = level_asset_pointers;
    *(s32 *)(g1 + 0x80) = arena_pos;
    p80 = &arena_pos;
    if (*(s32 *)(header + 0xC) != 0) {
        level_messages_load((s32 *)(header + *(s32 *)(header + (language_setting[0] << 2) + 0xC)), p80);
    }
    if (*(s32 *)(header + 0x4) != 0) {
        level_cameras_load(header + *(s32 *)(header + 0x4), p80);
    }
    if (*(s32 *)(header + 0x8) != 0) {
        level_sounds_load(header + *(s32 *)(header + 0x8), p80);
    }
    *(s32 *)(g1 + 0x8C) = arena_pos;
    if (*(s32 *)(header + 0x30) != 0) {
        libc_memset(sp, 0, 0x80);
        moby_pool_init(header + *(s32 *)(header + 0x30), sp, p80);
        *(s32 *)(g1 + 0x8C) = arena_pos;
        level_mobys_spawn(header + *(s32 *)(header + 0x30), &index_map, 0);
        level_moby_memory_reserve(p80);
    }
    if (*(s32 *)(header + 0x40) != 0 && *(s32 *)(header + 0x44) != 0) {
        level_camera_vars_load(pvar_table, pvar_data, p80);
        level_sound_vars_load(pvar_table, pvar_data, p80);
        *(s32 *)(g1 + 0x94) = arena_pos;
        moby_pvars_load((s32 *)pvar_table, (s32)pvar_data, p80, 0, 0);
        t = arena_pos - *(s32 *)(g1 + 0x94);
        *(s32 *)(g1 + 0x98) = arena_pos;
        moby_pvar_snapshot_size = t;
        arena_pos = align_up_end(t, 1, arena_pos);
    }
    if (*(s32 *)(header + 0x3C) != 0) {
        pvar_remap_moby_indices((s32 *)(header + *(s32 *)(header + 0x3C)), pvar_table, &index_map);
    }
    if (*(s32 *)(header + 0x48) != 0) {
        pvar_relocate_pointers((s32 *)(header + *(s32 *)(header + 0x48)), pvar_table);
    }
    g2 = level_asset_pointers;
    *(s32 *)(g2 + 0x60) = arena_pos;
    arena_pos = align_up_end(D_0021E948, 0x10, arena_pos);
    *(s32 *)(g2 + 0x74) = arena_pos;
    arena_pos = align_up_end(D_0021E94C, 0x10, arena_pos);
    *(s32 *)(g2 + 0x78) = arena_pos;
    arena_pos = align_up_end(D_0021E950, 0x10, arena_pos);
    func_L00_005BCAE0(D_004C8F48, 0, 0x110);
    if (*(s32 *)(header + 0x34) != 0) {
        moby_groups_load(header + *(s32 *)(header + 0x34), p80, &index_map);
    }
    var_a2 = moby_group_lists;
    var_a1 = 0;
    do {
        if (*var_a2 != 0) {
            D_004C8F48[var_a1] = 1;
        }
        var_a1 += 1;
        var_a2 += 1;
    } while (var_a1 < 0x110);
    if (*(s32 *)(header + 0x38) != 0) {
        pvar_shared_data_load((s32 *)(header + *(s32 *)(header + 0x38)), (s32)pvar_table, p80);
    }
    g3 = level_asset_pointers;
    *(s32 *)(g3 + 0x9C) = arena_pos;
    if (*(s32 *)(header + 0x5C) != 0) {
        level_grind_paths_load(header + *(s32 *)(header + 0x5C), p80);
    }
    if (*(s32 *)(header + 0x60) != 0) {
        func_L00_005D36E0(header + *(s32 *)(header + 0x60), p80);
    }
    if (*(s32 *)(header + 0x58) != 0) {
        level_volume_pills_load(header + *(s32 *)(header + 0x58), p80);
    }
    if (*(s32 *)(header + 0x4C) != 0) {
        level_sound_occluders_load(header + *(s32 *)(header + 0x4C), p80);
    }
    if (*(s32 *)(header + 0x50) != 0) {
        func_005D39D8(header + *(s32 *)(header + 0x50), p80);
    }
    if (*(s32 *)(header + 0x54) != 0) {
        func_005D3AA0(header + *(s32 *)(header + 0x54), p80);
    }
    if (*(s32 *)(header + 0x6C) != 0) {
        level_camera_volume_grid_load(header + *(s32 *)(header + 0x6C), p80);
    }
    particle_pool_reserve(p80);
    v = *(s32 *)(header + 0x74);
    if ((header + (v << 7)) != NULL) {
        level_animators_load(header + v, p80);
    }
    func_L00_005AD338();
    func_L00_005BCBF0((void *)*(s32 *)(g3 + 0x90), (void *)moby_static_begin, moby_static_snapshot_size);
    func_L00_005BCBF0((void *)*(s32 *)(g3 + 0x98), (void *)*(s32 *)(g3 + 0x94), moby_pvar_snapshot_size);
    return arena_pos;
}
