#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 a;
    s32 b;
} Entry;

typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    s32 first_area_free;
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 second_area_free;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[8];
    s32 f3C;
    s32 f40;
    s32 third_area_free;
    s32 f48;
    s32 total_size;
} Area;

typedef struct {
    u8 pad0[0xC3CC];
    u32 base;
    u32 offset;
    u32 size;
} Table;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} Prof;

typedef struct {
    u8 pad0[0x60];
    s32 player_count;
} Ctx;

extern s32 D_0023FFAC[];
extern s32 mp_menu_memory_start;
extern s32 mp_menu_memory_end;
extern s32 saved_local_player_count;
u8 mp_menu_data_loaded = 0;
extern s32 D_002209B8;
s32 mp_menu_data_buffer = 0;
extern Area mp_menu_memory_areas;
extern Table disc_file_table;
extern s32 mp_menu_asset_table[];
extern u8 *mp_skin_pack_table_own[];
extern u8 *mp_skin_pack_table_others[];
extern Prof online_session_state;
extern Ctx *mp_menu_manager;
extern u8 mp_image_buffer_mode_1[];
extern u8 mp_image_buffer_mode_2[];
extern u8 mp_image_buffer_mode_3[];
extern void mem_clear_quadword_pairs(void *, s32);
extern void disc_read_wait(s32);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern s32 func_L00_0061DCD8(void);
extern void func_L00_0061DE00(s32);
extern void mp_lobby_attach(s32, s32);
extern void mp_image_buffers_init(void);
extern void mp_menu_manager_start(s32, s32);

/* Loads the multiplayer menu data once: sets up its memory areas, reads the file into them,
   resolves its offset tables and records the free space. */
void mp_menu_data_load(void) {
    u8 *data;
    Entry *entry;
    s32 i;
    s32 top;
    s32 *first;
    s32 *second;

    if (mp_menu_data_loaded != 0) {
        return;
    }
    top = D_0023FFAC[0];
    mp_menu_memory_end = top;
    mp_menu_memory_start = top - 0xB00000;
    mem_clear_quadword_pairs((void *)mp_menu_memory_start, 0xB00000);
    mp_menu_memory_areas.f0 = mp_menu_memory_start;
    mp_menu_memory_areas.f48 = mp_menu_memory_end;
    disc_read_wait(1);
    data = (u8 *)(mp_menu_memory_end - 0x7D0000);
    disc_read_wait(1);
    disc_read_blocking(0, (u32)data, disc_file_table.offset + disc_file_table.base, disc_file_table.size, 0, 0, 0);
    mp_menu_data_buffer = (s32)data;
    mp_menu_memory_areas.f24 = (s32)data + ((s32 *)data)[0];
    mp_menu_memory_areas.f28 = mp_menu_memory_areas.f24 + ((s32 *)data)[1];
    mp_menu_memory_areas.f2C = (s32)data + ((s32 *)data)[2];
    entry = (Entry *)(data + 8);
    for (i = 0; i < 0x49; i++) {
        mp_menu_asset_table[i] = (s32)data + entry->a;
        mp_menu_memory_areas.f30 = (s32)data + entry->a + entry->b;
        entry++;
    }
    D_002209B8 = func_L00_0061DCD8();
    func_L00_0061DE00(mp_menu_memory_areas.f24);
    mp_menu_memory_areas.f3C = (s32)data + ((s32 *)data)[0x95];
    i = 0;
    second = (s32 *)(data + 0x258);
    first = (s32 *)(data + 0x254);
    for (; i < 0x2C; i++) {
        if (i & 1) {
            mp_skin_pack_table_others[i / 2] = data + 0x250 + i * 0x14;
        } else {
            mp_skin_pack_table_own[i / 2] = data + 0x250 + i * 0x14;
        }
        mp_menu_memory_areas.f40 = (s32)data + *first + *second;
        first += 5;
        second += 5;
    }
    mp_lobby_attach(mp_menu_memory_start, 0xC8000);
    mp_image_buffers_init();
    mem_clear_quadword_pairs(mp_image_buffer_mode_1, 0x16800);
    mem_clear_quadword_pairs(mp_image_buffer_mode_2, 0x16800);
    mem_clear_quadword_pairs(mp_image_buffer_mode_3, 0x16800);
    mp_menu_manager_start(mp_menu_memory_start + 0xC8000, 0x268000);
    mp_menu_manager->player_count = saved_local_player_count;
    online_session_state.f14 = saved_local_player_count;
    mp_menu_memory_areas.first_area_free = mp_menu_memory_areas.f10 - mp_menu_memory_areas.f8;
    mp_menu_memory_areas.second_area_free = mp_menu_memory_areas.f20 - mp_menu_memory_areas.f18;
    mp_menu_memory_areas.third_area_free = mp_menu_memory_areas.f48 - mp_menu_memory_areas.f40;
    mp_menu_memory_areas.total_size = mp_menu_memory_areas.f48 - mp_menu_memory_areas.f0;
    mp_menu_data_loaded = 1;
}
