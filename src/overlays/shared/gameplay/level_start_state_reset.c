#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2EF4];
    s32 vehicle;
    u8 pad2EF8[0x2F4C - 0x2EF8];
    s32 last_vehicle_moby;
    s32 last_vehicle_frame;
    u8 pad2F54[0x31F0 - 0x2F54];
} Player;

typedef struct {
    s16 f0;
    u8 pad2[0x7E];
} Slot;

typedef struct {
    s32 a[64];
    s32 b[64];
    s32 c[8];
    s32 f220;
    s32 f224;
    s32 f228;
} Tab;

typedef struct {
    u8 pad0[0xC];
    void (*fn)(void);
} Handler;

s32 moby_group_index_limit = 0;
extern u8 *moby_mission_end;
extern u8 *moby_pool_end;
extern s32 moby_pooled_group_first;
extern s32 moby_pooled_group_end;
extern s32 is_multiplayer;
extern s32 is_offline_arena_level;
extern s32 *hero_count_ptr;
extern Player hero_list[];
extern Slot D_00275838[];
extern u8 D_00275EC0[];
extern s32 D_0021EA94;
extern s32 D_0021EA98;
extern s32 D_0021EA9C;
extern s32 D_0021EAA0;
extern s32 D_0021EAA4;
extern s32 D_00222560;
extern s32 game_frame_count;
extern s32 D_00222340;
extern s32 D_0022255C;
extern s32 D_00222564;
extern s32 current_level;
extern u8 level_overlay_band_style_default[];
extern u8 level_overlay_band_style_listed_levels[];
extern u8 *level_overlay_band_style_data;
extern u8 *D_0021E3F8;
extern u8 D_0021EB94;
extern Tab D_00335B28;
extern s32 D_0021E7D8;
extern s32 D_00222F54;
extern s32 D_00222F64;
extern s32 D_0021EAC4;
extern u8 *moby_array;
extern void net_player_records_reset(void);
extern void camera_update_all(void);
extern void mem_clear_quadword_pairs(void *, s32);
extern void message_reset(void);
extern Handler *class_vtable_get(s32, s32, s32);
extern void squad_reset(void);
extern void pad_clear_history(s32);
extern void camera_system_reset(void);
extern void font_color_codes_on_level(void);
extern void point_lights_remove_all(void);
extern void func_L00_005D3B68(u8 *, u8 *);
extern void func_L00_005DB6C8(void);
extern void moby_groups_reset(void);
extern void moby_class_pools_reset(void);
extern void func_L00_005F16A8(void);
extern void func_L00_005F16E8(void);
extern void func_L00_005F1718(void);
extern void level_effects_reset(void);
extern void moby_collect_classes_19c4_2f6(void);
extern void hero_init_by_mode(s32, s32);
extern void vehicle_list_reset(void);
extern void shot_pool_reset(void);

/* Resets game state at level start: moby array end, per-player values, cameras, effects, HUD
   counters and many globals, then runs the hook registered by class 0x208A. */
void level_start_state_reset(void) {
    Handler *h;
    u8 *e;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    moby_pool_end = moby_mission_end;
    moby_mission_end[0x20] = 0xFF;
    moby_pooled_group_first = moby_group_index_limit;
    moby_pooled_group_end = moby_group_index_limit + 0x20;
    if (is_multiplayer == 0) {
        net_player_records_reset();
        hero_init_by_mode(0, 0);
        if (is_multiplayer == 0 && is_offline_arena_level == 1) {
            hero_init_by_mode(1, 0);
        }
        moby_collect_classes_19c4_2f6();
    }
    camera_system_reset();
    camera_update_all();
    pad_clear_history(0);
    point_lights_remove_all();
    moby_groups_reset();
    moby_class_pools_reset();
    level_effects_reset();
    func_L00_005F16A8();
    func_L00_005F16E8();
    func_L00_005F1718();
    if (is_multiplayer != 1) {
        e = (u8 *)hero_list;
        for (i = 0; i < *hero_count_ptr;) {
            if (*(s32 *)(e + 0x2EF4) != 0) {
                *(s32 *)(e + 0x2EF4) = 0;
            }
            *(s32 *)(e + 0x2F4C) = 0;
            *(s32 *)(e + 0x2F50) = 0;
            i++;
            e = (u8 *)&hero_list[i];
        }
    }
    vehicle_list_reset();
    shot_pool_reset();
    font_color_codes_on_level();
    for (j = 9; j >= 0; j--) {
        D_00275838[j].f0 = 0;
    }
    D_0021EA94 = 0xE0;
    D_0021EA98 = 0xE0;
    D_0021EA9C = 0xE0;
    D_0021EAA0 = 0xE0;
    D_0021EAA4 = 0xE0;
    D_00222560 = -1;
    game_frame_count = 0;
    D_00222340 = 0;
    D_0022255C = 0;
    D_00222564 = 0;
    mem_clear_quadword_pairs(D_00275EC0, 0x200);
    switch (current_level) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        level_overlay_band_style_data = level_overlay_band_style_listed_levels;
        break;
    default:
        level_overlay_band_style_data = level_overlay_band_style_default;
        break;
    }
    D_0021E3F8 = level_overlay_band_style_data;
    D_0021EB94 = 0;
    squad_reset();
    func_L00_005DB6C8();
    message_reset();
    D_00335B28.f228 = 5;
    D_0021E7D8 = 0;
    D_00222F54 = 0;
    D_00335B28.f224 = 0;
    D_00335B28.f220 = 0;
    for (k = 0; k < 64; k++) {
        D_00335B28.a[k] = 0;
        D_00335B28.b[k] = 0;
    }
    for (m = 7; m >= 0; m--) {
        D_00335B28.c[m] = 0;
    }
    D_00222F64 = 0;
    D_0021EAC4 = 0;
    h = class_vtable_get(0x208A, 0, 0x14);
    if (h != NULL && h->fn != NULL) {
        h->fn();
    }
    func_L00_005D3B68(moby_array, moby_pool_end);
}
