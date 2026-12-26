#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 x0;
    u8 pad02[0x7E];
} Slot005D6558;

typedef struct {
    u8 pad0000[0x2EF4];
    s32 vehicle;
    u8 pad2EF8[0x2F4C - 0x2EF8];
    s32 last_vehicle_moby;
    s32 last_vehicle_frame;
    u8 pad2F54[0x31F0 - 0x2F54];
} Player;

typedef struct {
    s32 a[0x40];
    s32 b[0x40];
    s32 c[8];
    s32 x220;
    s32 x224;
    s32 x228;
} Tab;

typedef struct {
    u8 pad[0xC];
    void (*fn)(void);
} Ent005D6558;

extern u8 *moby_mission_end;
extern u8 *D_0022256C;
u8 *moby_group_index_limit = 0;
extern u8 *moby_pooled_group_first;
extern u8 *D_002225A0;
extern s32 D_0021E734;
extern s32 D_0021E738;
extern s32 *hero_count_ptr;
extern Player hero_list_ntsc[];
extern Slot005D6558 D_00275938[];
extern u8 D_00275FC0[];
extern s32 D_0021EB24;
extern s32 D_00222660;
extern s32 D_0021EB14;
extern s32 D_0021EB18;
extern s32 D_0021EB1C;
extern s32 D_0021EB20;
extern s32 game_frame_count;
extern s32 D_00222440;
extern s32 D_0022265C;
extern s32 D_00222664;
extern s32 current_level;
extern u8 level_overlay_band_style_listed_levels[];
extern u8 level_overlay_band_style_default[];
extern u8 *level_overlay_band_style_data;
extern u8 *D_0021E478;
extern u8 D_0021EC14;
extern Tab D_00335B28;
extern s32 D_0021E858;
extern s32 D_00223054;
extern s32 D_00223064;
extern s32 D_0021EB44;
extern void *moby_array;

extern void net_player_records_reset(void);
extern void hero_init_by_mode(s32, s32);
extern void moby_collect_classes_19c4_2f6(void);
extern void camera_system_reset(void);
extern void camera_update_all(void);
extern void pad_clear_history(s32);
extern void point_lights_remove_all(void);
extern void moby_groups_reset(void);
extern void moby_class_pools_reset(void);
extern void level_effects_reset(void);
extern void func_L00_005F40B8(void);
extern void func_L00_005F40F8(void);
extern void func_L00_005F4128(void);
extern void vehicle_list_reset(void);
extern void shot_pool_reset(void);
extern void font_color_codes_on_level(void);
extern void mem_clear_quadword_pairs(void *, s32);
extern void squad_reset(void);
extern void func_L00_005DE048(void);
extern void message_reset(void);
extern Ent005D6558 *class_vtable_get_pal(s32, s32, s32);
extern void func_L00_005D6210(void *, void *);

/* Resets game state at level start: moby array end, per-player values, cameras, effects, HUD
   counters and many globals, then runs the hook registered by class 0x208A. */
void level_start_state_reset(void) {
    u8 *e;
    Ent005D6558 *r;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    D_0022256C = moby_mission_end;
    moby_mission_end[0x20] = 0xFF;
    moby_pooled_group_first = moby_group_index_limit;
    D_002225A0 = moby_group_index_limit + 0x20;
    if (D_0021E734 == 0) {
        net_player_records_reset();
        hero_init_by_mode(0, 0);
        if (D_0021E734 == 0 && D_0021E738 == 1) {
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
    func_L00_005F40B8();
    func_L00_005F40F8();
    func_L00_005F4128();
    if (D_0021E734 != 1) {
        e = (u8 *)hero_list_ntsc;
        for (j = 0; j < *hero_count_ptr;) {
            if (*(s32 *)(e + 0x2EF4) != 0) {
                *(s32 *)(e + 0x2EF4) = 0;
            }
            *(s32 *)(e + 0x2F4C) = 0;
            *(s32 *)(e + 0x2F50) = 0;
            j++;
            e = (u8 *)&hero_list_ntsc[j];
        }
    }
    vehicle_list_reset();
    shot_pool_reset();
    font_color_codes_on_level();
    for (i = 9; i >= 0; i--) {
        D_00275938[i].x0 = 0;
    }
    D_0021EB14 = 0xE0;
    D_0021EB18 = 0xE0;
    D_0021EB1C = 0xE0;
    D_0021EB20 = 0xE0;
    D_0021EB24 = 0xE0;
    D_00222660 = -1;
    game_frame_count = 0;
    D_00222440 = 0;
    D_0022265C = 0;
    D_00222664 = 0;
    mem_clear_quadword_pairs(D_00275FC0, 0x200);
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
    D_0021E478 = level_overlay_band_style_data;
    D_0021EC14 = 0;
    squad_reset();
    func_L00_005DE048();
    message_reset();
    D_00335B28.x228 = 5;
    D_0021E858 = 0;
    D_00223054 = 0;
    D_00335B28.x224 = 0;
    D_00335B28.x220 = 0;
    for (k = 0; k < 0x40; k++) {
        D_00335B28.a[k] = 0;
        D_00335B28.b[k] = 0;
    }
    for (n = 7; n >= 0; n--) {
        D_00335B28.c[n] = 0;
    }
    D_00223064 = 0;
    D_0021EB44 = 0;
    r = class_vtable_get_pal(0x208A, 0, 0x14);
    if (r != NULL && r->fn != NULL) {
        r->fn();
    }
    func_L00_005D6210(moby_array, D_0022256C);
}
