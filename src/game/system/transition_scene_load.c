/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Texture {
    s32 offset;
    u16 width;
    u16 height;
    s32 f8;
    s32 fC;
} Texture;
typedef struct ClassEntry {
    s32 offset;
    s32 id;
    s32 f8;
    s32 fC;
    s32 f10[4];
} ClassEntry;
typedef struct Spawn {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    f32 angle[3];
    f32 scale;
    s32 f20;
    s32 color;
} Spawn;
typedef struct MobyClass {
    char _p0[0x24];
    f32 scale;
} MobyClass;
typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    char _p21[3];
    MobyClass *cls;
    char _p28[4];
    f32 f2C;
    u8 f30;
    char _p31;
    s16 f32;
    char _p34[4];
    s32 f38;
    char _p3C[0x34];
    f32 scale;
    char _p74[0x4C];
    vu0_q basis[3];
    f32 angle[4];
} Moby;
typedef struct Hero {
    char _p0[0x270];
    vu0_q down;
    char _p280[0x2C70];
    s32 moby;
} Hero;
typedef struct Extent {
    s32 start;
    s32 size;
} Extent;
typedef struct SceneFileTable {
    char _p0[0x944];
    s32 base;
    Extent entries[1];
} SceneFileTable;
typedef struct MemoryLayout {
    char _p0[0x20];
    u8 *f20;
    char _p24[4];
    u8 *font_bank;
    char _p2C[0x28];
    u8 *f54;
    char _p58[0x50];
    u8 *heap_ptr;
} MemoryLayout;
typedef struct VramLayout {
    char _p0[0x2C];
    s32 texture_base;
    char _p30[0x14];
    s32 f44;
} VramLayout;
typedef struct LevelChangeState {
    char _p0[0xE];
    s16 chunk;
} LevelChangeState;
typedef union Colour {
    s32 word;
    u8 first;
} Colour;
typedef struct Fog {
    s32 fill_red;
    s32 fill_green;
    s32 fill_blue;
    s32 red;
    s32 green;
    s32 blue;
    f32 near;
    f32 far;
    f32 near_amount;
    f32 far_amount;
} Fog;
typedef struct ViewRenderParams {
    char _p0[0x228];
    f32 fog_near;
    f32 fog_far;
    char _p230[8];
    f32 fog_near_amount;
    f32 fog_far_amount;
    char _p240[0x10];
    Colour fog_red;
    Colour fog_green;
    Colour fog_blue;
    s32 fill_red;
    s32 fill_green;
    s32 fill_blue;
} ViewRenderParams;

extern Hero *hero_list[10];
extern f32 D_002211D0[1];
extern s32 D_002211E0[1];
extern s32 packet_buffer_size;
extern s32 is_online_game;
extern VramLayout vram_layout;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern s32 moby_class_slot[];
extern s32 extra_class_ids[];
extern s32 class_texture_mappings[];
extern s32 D_002469F0[];
extern LevelChangeState level_change_state;
extern SceneFileTable disc_file_table;
extern MemoryLayout memory_layout;
extern f32 frame_delta_seconds;
s32 scene_chunk_flags = 0;
extern s32 transition_scene_texture_count;
extern s32 tfrag_texture_sources[];
extern s32 D_00221400;
extern s32 moby_texture_data_addresses[];
extern u64 texture_state_packets[3];
extern s32 extra_class_count;
extern u8 *D_0022120C;
extern u8 point_lights[];
extern u8 point_light_slots[];
extern u8 D_0023F480[];
extern u8 default_directional_lights[];
extern Moby *moby_array;
extern Moby *moby_list_start;
extern Moby *moby_list_end;
extern s32 moby_vars_pool_block_count;
extern u8 *moby_vars_pool_base;
extern f32 transition_scene_spawn_w[];
s32 D_00220958 = 0;
extern u8 *particle_pool;
extern s32 D_002214E8;
extern s32 particle_first_free_index;
extern s32 particle_live_count;
extern u8 particle_used_bitmap[];
s32 level_sound_slot_count = 0;
extern ViewRenderParams view_render_params;
extern u8 fog_color_red;
extern u8 fog_color_green;
extern u8 fog_color_blue;
extern f32 fog_near_distance;
extern f32 fog_far_distance;
extern f32 fog_near_intensity;
extern f32 fog_far_intensity;
extern s32 D_002213B4;
extern s32 D_002213B0;
extern s32 D_002213B8;
extern f32 D_00221D30;
extern s32 D_00221434;
extern s32 D_002214F0;

extern s32 sce_gs_sync_v(s32);
extern void net_update(void);
extern void voice_headset_update(void);
extern void disc_read_wait(s32);
extern void disc_read_update(f32);
extern s32 disc_read_start(s32, u8 *, s32, s32, s32, s32, s32);
extern s32 disc_read_is_busy(void);
extern void view_load_fog_settings(s32);
extern void screen_info_setup(void);
extern void view_setup_projection(void);
extern void level_render_state_reset(void);
extern void screen_fade_to_black(s32, s32);
extern void fill_words(void *, s32, s32);
extern void mem_clear_quadword_pairs(void *, s32);
extern void mem_copy_quadword_pairs(void *, const void *, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void memory_layout_init_level(void);
extern void particle_textures_init(u8 *, u8 *, u8 *, s32);
extern void fx_textures_init(u8 *, s32);
extern void sprite_file_load(u8 *);
extern void level_textures_upload(u8 *, s32, s32, u8 *);
extern void moby_class_register_slot(u8 *, u8 *, s32 *, s32);
extern void font_bank_relocate(u8 *, u8 *);
extern void level_state_reset(void);
extern s32 file_decompress_from_disc_buffer(u8 *, u8 *);
extern void moby_init(Moby *, s32, s32);
extern u8 *moby_vars_pool_init(s32, u8 *);
extern void moby_pack_render_fields(Moby *, u32, s32, s32, s32);
extern void dma_buffer_reset(void);
extern void level_asset_load_abort(void);

static __inline__ void keep_alive(void) {
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
}

static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Loads the data chunk of the current menu scene: unpacks it, uploads its textures, registers its object classes,
 * creates its objects and applies its fog. */
void transition_scene_load(void) {
    const f32 *last_word;
    s32 i;
    s32 j;
    s32 k;
    Hero *hero;
    s32 size;
    s32 n;
    s32 addr;
    long tex0lo, tex0hi;
    s32 *chunk;
    MemoryLayout *regions;
    u8 *data;
    u8 *base;
    u8 *textures;
    u8 *list;
    u8 *heap_end;

    for (j = 0, hero = hero_list[0]; j < 10; hero = hero_list[++j]) {
        if (hero != 0) {
            vu0_q xy = vu0_pair_const_q(0, 0);
            vu0_q zw = vu0_pair_const_q(0xBF800000, 0);

            hero->down = vu0_set_xyz(hero->down, vu0_join(xy, zw));
            hero->moby = 0;
        }
    }
    for (k = 0; k < 1; k++) {
        D_002211D0[k] = 1.0f;
        D_002211E0[k] = 0;
    }
    packet_buffer_size = 0xE0000;
    memory_layout_init_level();
    keep_alive();
    level_state_reset();
    vram_alloc_base = vram_alloc_ptr = vram_layout.texture_base;
    fill_words(moby_class_slot, -1, 0x2800);
    fill_words(extra_class_ids, -1, 0x1E0);
    fill_words(class_texture_mappings, -1, 0xF00);
    fill_words(D_002469F0, 0, 0xF0);
    screen_info_setup();
    view_setup_projection();
    dma_buffer_reset();
    keep_alive();
    level_asset_load_abort();
    disc_read_wait(1);
    disc_read_start(0, memory_layout.f20 + 0x400000, disc_file_table.entries[level_change_state.chunk].start + disc_file_table.base,
                  disc_file_table.entries[level_change_state.chunk].size, 0, 0, 0);
    keep_alive();
    screen_fade_to_black(6, 0);
    keep_alive();
    while (disc_read_is_busy()) {
        sce_gs_sync_v(0);
        disc_read_update(frame_delta_seconds);
        keep_alive();
    }
    size = file_decompress_from_disc_buffer(memory_layout.f20 + 0x400000, memory_layout.f20);
    keep_alive();
    last_word = transition_scene_spawn_w;
    chunk = (s32 *)memory_layout.f20;
    heap_end = (u8 *)chunk + size;
    data = (u8 *)chunk + chunk[2];
    textures = (u8 *)chunk + chunk[1];
    base = data + chunk[23];
    memory_layout.f54 = heap_end;
    scene_chunk_flags = chunk[0];
    level_textures_upload(textures, chunk[4], 0, (u8 *)chunk + chunk[5]);
    if (scene_chunk_flags & 2) {
        Texture *t = (Texture *)((u8 *)chunk + chunk[8]);
        s32 count = chunk[7];

        transition_scene_texture_count = count;
        for (i = 0; i < count; i++) {
            addr = (s32)base + t[i].offset;
            tfrag_texture_sources[i] = addr + ((30 - plzcw_asm(t[i].width)) << 28);
        }
    }
    if (scene_chunk_flags & 4) {
        Texture *t = (Texture *)((u8 *)chunk + chunk[15]);
        s32 count = chunk[14];

        D_00221400 = count;
        for (i = 0; i < count; i++) {
            addr = (s32)base + t[i].offset;
            moby_texture_data_addresses[i] = addr + ((30 - plzcw_asm(t[i].width)) << 28);
        }
    }
    if (scene_chunk_flags & 1) {
        sprite_file_load(data + chunk[9]);
    }
    keep_alive();
    addr = (u32)(vram_layout.f44 + chunk[21] * 4) >> 8;
    tex0lo = (long)addr | 0x1DB08000;
    tex0hi = ((long)(s32)((u32)(vram_layout.texture_base + chunk[22]) >> 8) << 37) | ((long)0xB800 << 19);
    texture_state_packets[0] = (tex0lo | tex0hi) | ((long)-1 << 63);
    texture_state_packets[1] = 0xFFA0000000E0;
    texture_state_packets[2] = 0x0040000400004000;
    if (scene_chunk_flags & 4) {
        ClassEntry *entry;

        extra_class_count = 0;
        for (i = 0, entry = (ClassEntry *)((u8 *)chunk + chunk[12]); i < chunk[10]; i++, entry++) {
            u8 *model = entry->offset ? data + entry->offset : 0;

            if (entry->f8 == 0) {
                moby_class_register_slot(model, (u8 *)chunk + chunk[15], entry->f10, entry->id);
            }
        }
    }
    keep_alive();
    if (scene_chunk_flags & 2) {
        font_bank_relocate(memory_layout.font_bank = data + chunk[6], (u8 *)chunk + chunk[8]);
    }
    keep_alive();
    if (scene_chunk_flags & 0x10) {
        particle_textures_init((u8 *)chunk + chunk[16], data + chunk[24], (u8 *)chunk + chunk[18], chunk[17]);
    }
    list = (u8 *)chunk + chunk[20];
    D_0022120C = data + chunk[25];
    fx_textures_init(list, chunk[19]);
    mem_clear_quadword_pairs(point_lights, 0x100);
    mem_clear_quadword_pairs(point_light_slots, 0x180);
    mem_clear_quadword_pairs(D_0023F480, 0x400);
    mem_copy_quadword_pairs(D_0023F480, default_directional_lights, 0x40);
    keep_alive();
    if (scene_chunk_flags & 0xC) {
        s32 count = 0x40;
        Moby *moby;
        Spawn *spawn;
        s32 bytes;
        Moby *spare;
        vu0_q xy, zw;

        n = chunk[11];
        moby_array = (Moby *)heap_end;
        bytes = (n + 0x40) << 8;
        fill_words(heap_end, 0, bytes);
        heap_end += bytes;
        spawn = (Spawn *)((u8 *)chunk + chunk[13]);
        moby = moby_array;
        for (i = 0; i < n; i++) {
            moby_init(moby, spawn->id, 1);
            moby->f32 = 0xFF;
            moby->f30 = 0xFF;
            xy = vu0_load_pair(spawn->x, spawn->y);
            zw = vu0_load_pair(spawn->z, *last_word);
            moby->position = vu0_set_xyz(moby->position, vu0_join(xy, zw));
            moby->angle[0] = spawn->angle[0];
            moby->angle[1] = spawn->angle[1];
            moby->angle[2] = spawn->angle[2];
            if (moby->cls != 0) {
                moby->scale = spawn->scale * moby->cls->scale;
            } else {
                moby->scale = spawn->scale;
            }
            euler_basis(moby, moby->angle);
            moby_pack_render_fields(moby, spawn->f20, 0, 0, 0);
            moby->f38 = spawn->color;
            moby_pack_render_fields(moby, 0x303030, 0, 0, 0);
            keep_alive();
            spawn++;
            moby++;
        }
        moby_list_start = moby_array + n;
        moby_list_end = moby_list_start + count;
        moby_list_start->state = 0xFF;
        moby_vars_pool_block_count = count * 2;
        moby_vars_pool_base = heap_end;
        heap_end = moby_vars_pool_init(0x40, heap_end + count * 128);
        spare = moby_list_start + 1;
        for (i = 0; i < count; i++) {
            spare->state = 0xFE;
            spare++;
        }
    }
    if (scene_chunk_flags & 8) {
        packet_buffer_size = packet_buffer_size - 0x60000;
        D_00220958 = chunk[26];
    }
    heap_end += 0x400;
    particle_pool = heap_end;
    heap_end += 0x20000;
    D_002214E8 = -1;
    particle_first_free_index = 0;
    particle_live_count = 0;
    mem_clear_quadword_pairs(particle_used_bitmap, 0x200);
    level_sound_slot_count = chunk[44];
    regions = &memory_layout;
    if (chunk[43] != 0) {
        Fog *fog = (Fog *)((u8 *)chunk + chunk[43]);

        view_render_params.fill_red = fog->fill_red;
        view_render_params.fill_green = fog->fill_green;
        view_render_params.fill_blue = fog->fill_blue;
        view_render_params.fog_red.word = fog->red;
        view_render_params.fog_green.word = fog->green;
        view_render_params.fog_blue.word = fog->blue;
        view_render_params.fog_near = fog->near;
        view_render_params.fog_far = fog->far;
        view_render_params.fog_near_amount = fog->near_amount;
        view_render_params.fog_far_amount = fog->far_amount;
        fog_color_red = view_render_params.fog_red.first;
        fog_color_green = view_render_params.fog_green.first;
        fog_color_blue = view_render_params.fog_blue.first;
        fog_near_distance = view_render_params.fog_near;
        fog_far_distance = view_render_params.fog_far;
        fog_near_intensity = view_render_params.fog_near_amount;
        fog_far_intensity = view_render_params.fog_far_amount;
        gfx_set_fill_color(view_render_params.fill_red, view_render_params.fill_green, view_render_params.fill_blue);
        view_load_fog_settings(0);
    }
    D_002213B4 = 0;
    D_002213B0 = 0;
    D_002213B8 = 0;
    keep_alive();
    level_render_state_reset();
    regions->heap_ptr = heap_end;
    D_00221D30 = 983040.0f;
    D_00221434 = 0x3C0;
    D_002214F0 = 0x7D0000;
}
