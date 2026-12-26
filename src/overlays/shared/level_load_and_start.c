/* cflags: -G16 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct {
    s32 offset;
    u16 width;
    u16 height;
    s32 f8;
    s32 fC;
} Texture;

typedef struct {
    s32 offset;
    s32 id;
    s32 f8;
    s32 fC;
    u8 f10[16];
} ClassEntry;

typedef struct {
    s32 offset;
    s32 id;
    s32 f8;
    s32 fC;
    u8 f10[16];
    s16 f20[8];
} ShrubEntry;

typedef struct {
    u8 pad0[0x1A];
    s16 f1A;
    s32 f1C;
} Sound;

typedef struct {
    s16 offset;
    s16 count;
} Span;

typedef struct {
    u8 pad0[0xD];
    u8 soundCount;
    u8 padE[0x28 - 0xE];
    Sound *sounds;
} MobyClass;

typedef struct {
    s32 size;
    s32 lists;
    s32 groups;
    s32 base;
    s32 listCount;
    s32 pad14[3];
    s32 counts[0x80];
} SoundRemap;

typedef struct {
    s32 f0[3];
    s32 *fC;
    s32 f10;
    s32 pad14[3];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 pad50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 pad60;
    s32 f64;
    s32 f68;
    s32 pad6C[4];
    s32 f7C;
    s32 pad80[4];
    s32 f90;
    s32 f94;
    s32 f98;
    s32 pad9C[2];
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
} Slots;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 padC;
    s32 f10;
    s32 f14;
    s32 f18;
} Chunk;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 pad10[5];
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 pad30[6];
    u64 f48[3];
    u64 f60[3];
    u64 f78[3];
} ClassTextures;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x13 - 8];
    u8 f13;
    u8 f14;
    u8 f15;
    u8 pad16[3];
    u8 f19;
    u8 f1A;
    u8 pad1B;
    s32 f1C;
    s32 f20;
} LoadState;

typedef struct {
    s32 sector;
    s32 size;
} Extent;

typedef struct {
    u8 pad0[0xCBB4];
    s32 fCBB4;
    u8 padCBB8[8];
    s32 fCBC0;
    s32 fCBC4;
    u8 padCBC8[0x40];
    Extent fCC08;
    u8 padCC10[0x400];
    Extent fD010[(0xD810 - 0xD010) / 8];
    Extent fD810;
} Disc;

typedef struct {
    u8 pad0[0x24];
    s32 class_data;
    u8 pad28[0x57 - 0x28];
    u8 joint_count;
    s32 joint_matrices;
    u8 pad5C[0xA4 - 0x5C];
    u8 grid_cells;
    u8 fA5;
    u8 fA6;
    u8 fA7;
    u8 padA8[0x100 - 0xA8];
} Moby;

typedef struct {
    s32 pad0[4];
    s32 f10;
} State244200;

extern u8 D_001170D0[];
extern LoadState level_asset_load;
extern Disc disc_file_table;
extern ClassTextures streamed_bank_state_full;
extern s32 vram_layout[];
extern s32 *D_00206BC0[0x80];
extern s32 level_core_data;
extern s32 *level_core_header_pointer;
extern s32 *level_challenge_bank_offsets;
extern s32 *level_class_sound_lists[1];
extern s32 challenge_load_file_id;
extern s32 challenge_load_chunk;
extern s32 loading_challenge_id;
extern s32 current_level;
extern s32 is_multiplayer;
extern s32 moby_static_snapshot_size;
extern s32 moby_pvar_snapshot_size;
u8 moby_identity_texture_map[16] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
extern s32 current_challenge_id;
extern Moby *moby_static_begin;
extern Moby *moby_static_end;
extern s32 D_002221CC;
extern s32 sound_def_count[1];
extern Sound *sound_defs[1];
extern s32 occlusion_enabled;
extern s32 D_00222300;
extern s32 light_volumes;
extern s32 light_volume_count;
extern s32 D_00222398;
extern Quad height_map_origin;
extern Quad D_002223C0;
extern Quad D_002223D0;
extern Quad height_map_cell_size;
extern s32 height_map;
extern Moby *moby_array;
extern s32 D_00222458;
extern s32 D_00222460;
extern Moby *moby_pool_end;
extern s32 shrub_texture_count;
extern s32 D_00222D80;
extern s32 tfrag_count;
extern s32 D_00222D98;
extern s32 tie_texture_count;
extern s32 D_00222EF8;
extern Slots level_asset_pointers;
extern State244200 D_00244200;
extern Chunk chunk_state;
extern u64 D_00247760[][3];
extern u64 D_002478E0[];
extern u64 D_002478F8[];
extern MobyClass *moby_class_pointers[];
extern s16 moby_class_slot_ids[];
extern u8 class_slot_by_id[];
extern s32 level_asset_texture_addresses[];
extern s32 D_0024C5F0[];
extern s32 D_0024CD70[][4];
extern s32 D_0026C560[];
extern s32 shrub_classes[];
extern s32 shrub_texture_addresses[];
extern s32 level_texture_addresses[];
extern s32 tie_classes[];
extern s32 tie_texture_addresses[];

extern void flush_cache(s32);
extern void net_update(void);
extern void voice_headset_update(void);
extern void disc_read_wait(s32);
extern u32 disc_read_blocking(s32, u32, u32, u32, u32, s32, s32);
extern void fill_words(void *, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void mem_copy_quadword_pairs(void *, const void *, s32);
extern s32 game_is_challenge_mode(void);
extern void particle_textures_init(u8 *, s32, u8 *, s32);
extern void fx_textures_init(u8 *, s32);
extern void sprite_file_load(s32);
extern void moby_class_copy_settings(s32, s32);
extern void hud_header_load_banks(void);
extern void level_textures_upload(s32, s32, s32, u8 *);
extern void moby_class_register_slot(s32, u8 *, u8 *, s32);
extern void font_bank_relocate(s32, u8 *);
extern s32 file_decompress_from_disc_buffer(s32, s32);
extern void moby_update_pose(Moby *);
extern s32 joint_pool_alloc(Moby *);
extern void moby_update_bounds(Moby *);
extern s32 nav_graph_load(s32, s32, s32);
extern void vif0_send_chain_once(u8 *);
extern void cheat_values_apply_changes(s32);
extern void moby_apply_challenge_mode_scaling(Moby *);
extern s32 func_L00_005CC578(void);
extern void height_map_header_set(s32);
extern void tie_class_register(s32, u8 *, u8 *, s32);
extern void shrub_class_register(s32, u8 *, u8 *, s16 *, s32);
extern void func_L00_005CF0D0(s32);
extern void moby_class_size_report(u8 *, s32, u8 *);
extern void func_L00_005CF348(u8 *, s32);
extern void func_L00_005CF440(void);
extern void chunk_visibility_update(s32);
extern void chunk_switch(s32, s32);
extern s32 align_up_end(s32, s32, s32);
extern void level_animators_clear_state(void);
extern void level_start_state_reset(void);
extern s32 level_gameplay_load(s32, s32, s32);
extern s32 level_load_scenery(s32, s32, s32);
extern void moby_assign_occlusion_bits(void);
extern void func_L00_005DB640(void);
extern void checkpoint_clear_level(void);
extern void checkpoint_restore_level(void);
extern void matrix_table_set_identity_level(void);
extern void moby_scale_damage_vars_arena(Moby *);
extern s32 level_asset_load_start(s32, s32);
extern void level_mobys_restart(s32);

/* Runs the two idle steps when the game asks for them. */
static __inline__ void keep_alive(void)
{
    if (is_multiplayer == 1) {
        voice_headset_update();
        net_update();
    }
}

/* Whether the current level is a menu or one of the high numbers. */
static __inline__ s64 is_online_level(void)
{
    s32 r = 0;

    if (current_level == 0 || current_level >= 0x28) {
        r = 1;
    }
    return r;
}

/* Address of a texture with its size class in the top four bits. */
static __inline__ s32 texture_address(s32 base, s32 offset, u32 width)
{
    return base + offset + ((30 - plzcw_asm(width)) << 28);
}

/* Sets up the level: with load set, unpacks its archive, registers its textures and classes, places its tables and its gameplay data; then starts the level, from the saved state when resume is set. Returns 0.
   The first copy stands in a do-while (0): written plainly, its size is loaded before the two addresses, which the disc does not do. */
s32 level_load_and_start(s32 load, s32 resume)
{
    s32 *header;
    u8 *bytes;
    s32 dest;
    s32 base;
    s32 *archive;
    s32 size;
    s32 used;

    if (load) {
        hud_header_load_banks();
        do {
            copy_aligned(level_core_header_pointer, (void *)level_core_data, 0x70);
        } while (0);
    }
    header = level_asset_pointers.fC;
    bytes = (u8 *)header;
    base = (s32)level_core_data;
    archive = level_core_header_pointer;
    keep_alive();
    dest = level_asset_pointers.f20;
    if (load) {
        matrix_table_set_identity_level();
        chunk_state.f0 = 0;
        mem_copy_quadword_pairs(header, (void *)(archive[4] + base), archive[5]);
        level_textures_upload(archive[6] + base, header[0], header[0x84 / 4], bytes + header[1]);
        if (!is_online_level()) {
            level_asset_pointers.f24 = dest;
            copy_aligned((void *)dest, (void *)(base + archive[0x68 / 4]), archive[0x6C / 4]);
            dest = (dest + archive[0x6C / 4] + 0xF) & ~0xF;
        } else {
            level_asset_pointers.f24 = 0;
        }
        keep_alive();
        size = file_decompress_from_disc_buffer(archive[0x50 / 4] + base, dest);
        level_asset_pointers.f38 = dest + header[0x60 / 4];
        keep_alive();
        D_002478E0[0] = (s32)((vram_layout[0x44 / 4] + header[0x90 / 4] * 4) >> 8) | 0x1DB08000 | ((s64)0xB800 << 19) |
            ((s64)((vram_layout[0x2C / 4] + header[0x94 / 4]) >> 8) << 37) | ((s64)-1 << 63);
        D_002478E0[1] = 0xFFA0000000E0;
        D_002478E0[2] = 0x0040000400004000;
        D_002478F8[0] = (s32)((vram_layout[0x44 / 4] + header[0x98 / 4] * 4) >> 8) | 0x19B04000 | ((s64)0xB000 << 19) |
            ((s64)((vram_layout[0x2C / 4] + header[0x9C / 4]) >> 8) << 37) | ((s64)-1 << 63);
        D_002478F8[1] = 0xFFA0000000E0;
        D_002478F8[2] = 0x0040000400004000;
        {
            Texture *textures = (Texture *)(bytes + header[0x34 / 4]);
            s32 count = header[0x30 / 4];
            s32 i;

            D_00222D98 = count;
            for (i = 0; i < count; i++) {
                level_texture_addresses[i] = texture_address(level_asset_pointers.f38, textures[i].offset, textures[i].width);
            }
        }
        {
            Texture *textures = (Texture *)(bytes + header[0x3C / 4]);
            s32 count = header[0x38 / 4];
            s32 i;

            D_00222460 = count;
            for (i = 0; i < count; i++) {
                level_asset_texture_addresses[i] = texture_address(level_asset_pointers.f38, textures[i].offset, textures[i].width);
            }
        }
        {
            Texture *textures = (Texture *)(bytes + header[0x44 / 4]);
            s32 count = header[0x40 / 4];
            s32 i;

            tie_texture_count = count;
            for (i = 0; i < count; i++) {
                tie_texture_addresses[i] = texture_address(level_asset_pointers.f38, textures[i].offset, textures[i].width);
            }
        }
        {
            Texture *textures = (Texture *)(bytes + header[0x4C / 4]);
            s32 count = header[0x48 / 4];
            s32 i;

            shrub_texture_count = count;
            for (i = 0; i < count; i++) {
                shrub_texture_addresses[i] = texture_address(level_asset_pointers.f38, textures[i].offset, textures[i].width);
            }
        }
        keep_alive();
        level_asset_pointers.f28 = dest + header[0x8 / 4];
        font_bank_relocate(level_asset_pointers.f28, bytes + header[0x34 / 4]);
        chunk_state.f8 = level_asset_pointers.f28;
        if (header[0xC / 4] != 0) {
            s32 data = dest + header[0xC / 4];

            level_asset_pointers.f2C = data;
            occlusion_enabled = data;
        } else {
            level_asset_pointers.f2C = 0;
            occlusion_enabled = 0;
        }
        if (header[0x10 / 4] != 0) {
            s32 data = dest + header[0x10 / 4];

            level_asset_pointers.f30 = data;
            sprite_file_load(data);
        } else {
            D_00222D80 = 0;
            level_asset_pointers.f30 = 0;
        }
        keep_alive();
        {
            s32 data = dest + header[0x14 / 4];

            level_asset_pointers.f34 = data;
            func_L00_005CF0D0(data);
        }
        chunk_state.f4 = level_asset_pointers.f34;
        keep_alive();
        {
            ClassEntry *entry;
            s32 i;

            for (i = 0, entry = (ClassEntry *)(bytes + header[0x1C / 4]); i < header[0x18 / 4]; i++, entry++) {
                s32 model = entry->offset ? dest + entry->offset : 0;

                if (entry->f8 != 0) {
                    if (entry->f8 == 1) {
                        s32 j;

                        for (j = 0; j < 2; j++) {
                            D_00247760[j][0] = streamed_bank_state_full.f48[j];
                            D_00247760[j][1] = 0xFFA0000000E0;
                            D_00247760[j][2] = 0x0040000400004000;
                        }
                    } else if (entry->f8 == 2) {
                        s32 j;

                        for (j = 0; j < 2; j++) {
                            D_00247760[j][0] = streamed_bank_state_full.f60[j];
                            D_00247760[j][1] = 0xFFA0000000E0;
                            D_00247760[j][2] = 0x0040000400004000;
                        }
                    } else if (entry->f8 == 3) {
                        s32 j;

                        for (j = 0; j < 3; j++) {
                            D_00247760[j][0] = streamed_bank_state_full.f78[j];
                            D_00247760[j][1] = 0xFFA0000000E0;
                            D_00247760[j][2] = 0x0040000400004000;
                        }
                    } else {
                        D_00247760[0][0] = (vram_layout[0x10 / 4] >> 8) | 0xC004000 | ((((s64)0x8000 << 29) | 0x9800) << 19);
                        D_00247760[0][1] = 0xFFA0000000E0;
                        D_00247760[0][2] = 0x0040000400004000;
                    }
                    moby_class_register_slot(model, 0, moby_identity_texture_map, entry->id);
                    D_0024C5F0[D_00222458 - 1] = 0xFFFC0000;
                    fill_words(D_0024CD70[D_00222458 - 1], -1, 0x10);
                } else {
                    moby_class_register_slot(model, bytes + header[0x3C / 4], entry->f10, entry->id);
                }
            }
        }
        level_asset_pointers.f44 = (s32)moby_class_pointers[0];
        moby_class_size_report(bytes + header[0x1C / 4], header[0x18 / 4], bytes + header[0x24 / 4]);
        D_0026C560[0] = 0;
        {
            u16 *ids = (u16 *)(bytes + header[0xAC / 4]);

            while ((s16)*ids >= 0) {
                s32 slot = class_slot_by_id[(s16)*ids];

                if (slot != 0xFF) {
                    D_0024C5F0[slot] = 0xFFF00000;
                }
                ids++;
            }
        }
        if (level_asset_pointers.fB0 != 0) {
            s32 slot = class_slot_by_id[0x23F7];

            if (slot != 0xFF) {
                streamed_bank_state_full.fC = (s32)moby_class_pointers[slot];
                moby_class_copy_settings(streamed_bank_state_full.f4, streamed_bank_state_full.fC);
                moby_class_pointers[slot] = (MobyClass *)streamed_bank_state_full.f4;
                D_0024C5F0[slot] = 0xFFFC0000;
                fill_words(D_0024CD70[slot], -1, 0x10);
                if (level_asset_pointers.fB4 != 0) {
                    streamed_bank_state_full.f2C = streamed_bank_state_full.fC;
                    moby_class_copy_settings(streamed_bank_state_full.f24, streamed_bank_state_full.f2C);
                }
            }
        }
        keep_alive();
        {
            ClassEntry *entry;
            s32 i;

            for (i = 0, entry = (ClassEntry *)(bytes + header[0x24 / 4]); i < header[0x20 / 4]; i++, entry++) {
                tie_class_register(dest + entry->offset, bytes + header[0x44 / 4], entry->f10, entry->id);
            }
        }
        if (tie_classes[0] != 0) {
            level_asset_pointers.f48 = tie_classes[0];
        }
        func_L00_005CF348(bytes + header[0x24 / 4], header[0x20 / 4]);
        keep_alive();
        {
            ShrubEntry *entry;
            s32 i;

            for (i = 0, entry = (ShrubEntry *)(bytes + header[0x2C / 4]); i < header[0x28 / 4]; i++, entry++) {
                shrub_class_register(dest + entry->offset, bytes + header[0x4C / 4], entry->f10, entry->f20, entry->id);
            }
        }
        if (shrub_classes[0] != 0) {
            level_asset_pointers.f4C = shrub_classes[0];
        }
        keep_alive();
        {
            s32 data = dest + header[0x68 / 4];

            level_asset_pointers.f40 = data;
            D_002221CC = data;
        }
        fx_textures_init(bytes + header[0x5C / 4], header[0x58 / 4]);
        keep_alive();
        if (header[0xA4 / 4] != 0) {
            height_map_header_set(dest + header[0xA4 / 4]);
        } else {
            height_map = 0;
            height_map_origin = 0;
            D_002223C0 = 0;
            D_002223D0 = 0;
            height_map_cell_size = 0;
        }
        if (header[0xA8 / 4] != 0) {
            D_00222300 = dest + header[0xA8 / 4];
        } else {
            D_00222300 = 0;
        }
        {
            s32 data = dest + header[0x64 / 4];
            u8 *list;

            level_asset_pointers.f3C = data;
            list = bytes + header[0x54 / 4];
            particle_textures_init(bytes + header[0x6C / 4], data, list, header[0x50 / 4]);
        }
        if (header[0x78 / 4] != 0) {
            s16 *data = (s16 *)(dest + header[0x78 / 4]);
            s32 first = (s32)data + 0x10;

            light_volumes = first;
            light_volume_count = data[0];
            D_00222398 = first + *(s32 *)&data[4];
        } else {
            light_volume_count = 0;
            light_volumes = 0;
            D_00222398 = 0;
        }
        keep_alive();
        dest = (dest + size + 0x3F) & ~0x3Fu;
        if (tfrag_count != chunk_state.f18) {
            s32 length;

            chunk_state.f10 = dest;
            length = header[0x30 / 4] * 16;
            dest += length;
            mem_copy_quadword_pairs((void *)chunk_state.f10, bytes + header[0x34 / 4], length);
            chunk_state.f14 = dest;
            dest = (dest + chunk_state.f18 * 2 + 0x7F) & ~0x3Fu;
            func_L00_005CF440();
        }
        {
            Span *span = (Span *)(bytes + header[0x70 / 4]);
            u8 *start = (u8 *)span;
            s32 count = span->count;
            u8 *sounds = start + span->offset;
            s32 length;
            u8 *map;
            s32 i;

            sound_def_count[0] = count;
            sound_defs[0] = (Sound *)dest;
            length = count * 32;
            copy_aligned((void *)dest, sounds, length);
            span++;
            dest += length;
            map = start + span->offset;
            for (i = 0; i < sound_def_count[0]; i++) {
                if (sound_defs[0][i].f1A >= span->count) {
                    sound_defs[0][i].f1A = -1;
                } else {
                    sound_defs[0][i].f1A = *(u16 *)(sound_defs[0][i].f1A * 4 + (s32)map);
                }
                sound_defs[0][i].f1C = 3;
            }
        }
        level_asset_pointers.fA4 = (dest + 0xF) & ~0xFu;
        {
            SoundRemap *remap = (SoundRemap *)(bytes + header[0xB4 / 4]);
            s32 data;
            s32 *groups;
            ClassEntry *entry;
            s32 i;
            s32 group;

            copy_aligned((void *)level_asset_pointers.fA4, remap, remap->size);
            data = level_asset_pointers.fA4;
            level_class_sound_lists[0] = (s32 *)(data + remap->lists);
            for (i = 0; i < remap->listCount; i++) {
                if (level_class_sound_lists[0][i] == 0xFFFFFFFF) {
                    level_class_sound_lists[0][i] = 0;
                } else {
                    level_class_sound_lists[0][i] = level_class_sound_lists[0][i] + data + remap->base;
                }
            }
            groups = (s32 *)(data + remap->groups);
            for (group = 0; group < 0x80; group++) {
                if (groups[group] != -1) {
                    s32 j;

                    D_00206BC0[group] = (s32 *)(data + groups[group]);
                    for (j = 0; j < remap->counts[group]; j++) {
                        if (D_00206BC0[group][j] == 0xFFFFFFFF) {
                            D_00206BC0[group][j] = 0;
                        } else {
                            D_00206BC0[group][j] = D_00206BC0[group][j] + data + remap->base;
                        }
                    }
                } else {
                    D_00206BC0[group] = 0;
                }
            }
            dest = (dest + remap->size + 0xF) & ~0xFu;
            for (i = 0, entry = (ClassEntry *)(bytes + header[0x1C / 4]); i < remap->listCount; i++, entry++) {
                s32 slot = class_slot_by_id[entry->id];

                if (moby_class_slot_ids[slot] == entry->id) {
                    s32 j;

                    for (j = 0; j < moby_class_pointers[slot]->soundCount; j++) {
                        moby_class_pointers[slot]->sounds[j].f1A = ((s32 *)level_class_sound_lists[0][i])[j];
                        moby_class_pointers[slot]->sounds[j].f1C = 3;
                    }
                }
            }
        }
        {
            s32 first = disc_file_table.fCBC0;
            s32 second = disc_file_table.fCBC4;

            dest = (dest + 0x3F) & ~0x3Fu;
            if (is_online_level()) {
                level_asset_pointers.f64 = 0;
                level_asset_pointers.f68 = 0;
                level_asset_pointers.f5C = 0;
                level_asset_pointers.f7C = dest;
            } else {
                s32 next;

                level_asset_pointers.f5C = dest;
                next = align_up_end(first, 0x10, dest);
                level_asset_pointers.f64 = next;
                if (level_asset_load.f15 != 0) {
                    s32 last = align_up_end(second, 0x10, next);

                    level_asset_pointers.f68 = last;
                    level_asset_pointers.f7C = align_up_end(second, 0x10, last);
                } else {
                    level_asset_pointers.f68 = 0;
                    level_asset_pointers.f7C = align_up_end(second, 0x10, next);
                }
            }
            level_asset_load.f1C = level_asset_pointers.f64;
            if (level_asset_load.f15 != 0) {
                level_asset_load.f20 = level_asset_pointers.f68;
            } else {
                level_asset_load.f20 = level_asset_pointers.f64;
            }
        }
    }
    keep_alive();
    used = 0;
    if (level_asset_load.f14 != 0) {
        Moby *moby;

        level_asset_load.f14 = 0;
        level_mobys_restart(1);
        copy_aligned(moby_static_begin, (void *)level_asset_pointers.f90, moby_static_snapshot_size);
        copy_aligned((void *)level_asset_pointers.f94, (void *)level_asset_pointers.f98, moby_pvar_snapshot_size);
        vif0_send_chain_once(D_001170D0);
        for (moby = moby_static_begin; moby < moby_static_end; moby++) {
            moby->grid_cells = 0xFF;
            moby->fA5 = 0xFF;
            moby->fA6 = 0xFF;
            moby->fA7 = 0xFF;
            if (moby->joint_count != 0) {
                joint_pool_alloc(moby);
                if (moby->joint_matrices != 0) {
                    moby_update_pose(moby);
                }
            }
            if (moby->class_data != 0) {
                moby_update_bounds(moby);
            }
        }
    } else {
        s32 low = (s32)level_asset_pointers.fC;
        s32 high = level_asset_pointers.f10 * 2 - low;
        s32 saved = level_asset_pointers.f24;
        s32 data;
        s32 packed;
        s32 unpacked;

        if (load) {
            fill_words((void *)low, 0, high - low);
            packed = low;
            data = high - ((archive[0x64 / 4] + 0xFF) & ~0xFF);
            copy_aligned((void *)data, (void *)(base + archive[0x60 / 4]), archive[0x64 / 4]);
            unpacked = file_decompress_from_disc_buffer(base + archive[0x58 / 4], packed);
            if (!is_online_level() && challenge_load_file_id >= 0 && !func_L00_005CC578()) {
                s32 *banks = level_challenge_bank_offsets;

                if (banks[0] > 0 && banks[1] > 0) {
                    level_asset_load.f19 = 1;
                    file_decompress_from_disc_buffer((s32)banks + banks[0] - (disc_file_table.fD010[challenge_load_file_id].sector << 11), level_asset_pointers.f5C);
                } else {
                    level_asset_load.f19 = 0;
                }
                if (banks[2] > 0 && banks[3] > 0) {
                    level_asset_load.f1A = 1;
                    file_decompress_from_disc_buffer((s32)level_challenge_bank_offsets + banks[2] - (disc_file_table.fD010[challenge_load_file_id].sector << 11), level_asset_load.f20);
                } else {
                    level_asset_load.f1A = 0;
                }
            }
            level_asset_pointers.f54 = level_load_scenery(low, unpacked, level_asset_pointers.f7C);
            used = 1;
            if (current_level == 0x29 || current_level == 0x3D) {
                chunk_switch(1, 0);
            }
            unpacked = file_decompress_from_disc_buffer(data, low);
            level_asset_pointers.fA8 = level_asset_pointers.f58 = level_gameplay_load(low, unpacked, level_asset_pointers.f54);
        } else {
            used = 1;
            packed = low + (disc_file_table.fD810.size << 11);
            disc_read_wait(1);
            disc_read_blocking(0, low, disc_file_table.fD810.sector + disc_file_table.fCBB4, disc_file_table.fD810.size, 0, 0, 0);
            flush_cache(0);
            unpacked = file_decompress_from_disc_buffer(low, packed);
            flush_cache(0);
            level_asset_pointers.f54 = level_load_scenery(packed, unpacked, level_asset_pointers.f7C);
            data = (s32)level_asset_pointers.fC;
            packed = data + (disc_file_table.fCC08.size << 11);
            disc_read_wait(1);
            disc_read_blocking(0, data, disc_file_table.fCC08.sector + disc_file_table.fCBB4, disc_file_table.fCC08.size, 0, 0, 0);
            flush_cache(0);
            unpacked = file_decompress_from_disc_buffer(data, packed);
            flush_cache(0);
            level_asset_pointers.fA8 = level_asset_pointers.f58 = level_gameplay_load(packed, unpacked, level_asset_pointers.f54);
            loading_challenge_id = current_challenge_id;
            level_asset_load_start(level_asset_load.f0, 0);
        }
        if (!func_L00_005CC578()) {
            if (saved != 0) {
                file_decompress_from_disc_buffer(saved, packed);
                level_asset_pointers.fA8 = nav_graph_load(packed, level_asset_pointers.f58, level_asset_pointers.fAC);
            } else {
                level_asset_pointers.fA8 = level_asset_pointers.f58;
            }
        }
        level_animators_clear_state();
        if (level_asset_load.f13 != 0) {
            level_asset_load.f13 = 0;
            if (!func_L00_005CC578()) {
                level_mobys_restart(0);
            }
        } else if (is_multiplayer == 0 && !func_L00_005CC578()) {
            if (challenge_load_file_id >= 0) {
                func_L00_005DB640();
                chunk_switch(challenge_load_chunk, 0);
                level_asset_load.f4 = challenge_load_file_id;
                current_challenge_id = loading_challenge_id;
                level_mobys_restart(0);
                level_asset_load.f4 = -1;
                challenge_load_file_id = -1;
            } else {
                level_mobys_restart(0);
            }
        }
    }
    if (current_level != 0) {
        level_start_state_reset();
    }
    moby_assign_occlusion_bits();
    keep_alive();
    if (tfrag_count != chunk_state.f18) {
        chunk_visibility_update(chunk_state.f0);
    }
    keep_alive();
    if (resume) {
        checkpoint_restore_level();
    } else {
        checkpoint_clear_level();
    }
    D_00244200.f10 = 0;
    if (game_is_challenge_mode()) {
        Moby *moby;

        for (moby = moby_array; moby != moby_pool_end; moby++) {
            moby_apply_challenge_mode_scaling(moby);
        }
    }
    {
        Moby *moby;

        for (moby = moby_array; moby != moby_pool_end; moby++) {
            moby_scale_damage_vars_arena(moby);
        }
    }
    D_00222EF8 = 0;
    cheat_values_apply_changes(used);
    return 0;
}
