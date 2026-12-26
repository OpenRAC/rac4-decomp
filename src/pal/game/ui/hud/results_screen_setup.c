/* cflags: @divpad -ffast-math */
/* PAL version of func_004B4348: the caption is scaled from its own size, after its text is set, instead of to
   a fixed size. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Tri;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
} Elem;

typedef struct {
    Elem items[0x40];
    s32 pad300;
} Table;

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    u8 pad10[4];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[4];
    s32 f2C;
    u8 f30[0x18];
    u8 f48[0x18];
    u8 pad60[0x24];
    s32 f84;
    u8 pad88[0xDC];
    s32 f164;
    u8 pad168[0x10];
    s32 f178;
} State;

typedef struct {
    u8 pad0[0xBD];
    u8 fBD;
} Struct;

extern State results_screen_state;
extern Tri results_screen_unlock_elements[3];
extern void* results_screen_widgets;
extern Struct game_settings;
extern s32 current_challenge_index;
extern Table level_progress[];
extern s32 D_003D1D40[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 current_level;
extern s32 results_screen_tinted_elements[11];
extern Pair results_screen_stat_rows[6];
extern u8 results_screen_rewards_image_asset[];
extern u8 results_screen_default_image_asset[];
extern u8 results_screen_local_play_image_asset[];
void mission_results_get(s32*);
void* ui_id_offset(void*, s32);
s32 gui_element_set_visible_ntsc(void*, s32);
s32 gui_element_apply_anim_frame(void*, s32);
s32 gui_element_set_size_ntsc(void*, f32, f32);
s32 gui_element_get_size(void*, f32*, f32*);
s32 gui_element_set_position_ntsc(void*, f32, f32);
s32 challenge_id_get_ntsc(s32, s32);
void* vendor_weapon_level_up(s32);
s32 text_get_ntsc(s32);
s32 gui_element_set_text_ntsc(void*, s32);
s32 ui_player_get_color(s32, s32);
s32 gui_element_set_color_ntsc(void*, s32);
void results_screen_format_time(void);
void results_screen_format_number(void);
void results_screen_format_number_with_total(void);
void results_screen_add_stat_row_ntsc(s32, void*, s32, s32);
void asset_cache_release_handle_ntsc(s32);
s32 asset_cache_request(void*, s32);
s32 gui_image_set_source(void*, s32);
s32 gui_element_set_image_index_ntsc(void*, s32);
void func_00498C98(void*);
void results_screen_set_unlock_slot_ntsc(s32, void*);

/* Builds the results screen from the mission statistics: headline, player colors, stat rows and
   unlock slots, or a single message when there is no result. */
void results_screen_setup(void) {
    s32 i;
    s32 m;
    s32 mission;
    s32 level;
    s32 color;
    s32 j;
    s32 k;
    f32 width;
    f32 height;

    mission_results_get(&results_screen_state.f8);
    for (m = 0; m < 3; m++) {
        gui_element_set_visible_ntsc(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f4), 0);
        gui_element_apply_anim_frame(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f4), 1);
        gui_element_set_visible_ntsc(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f0), 0);
        gui_element_apply_anim_frame(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f0), 1);
        gui_element_set_visible_ntsc(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f8), 0);
    }

    gui_element_set_size_ntsc(ui_id_offset(&results_screen_widgets, 0xE), 0.75f, 0.75f);
    gui_element_set_position_ntsc(ui_id_offset(&results_screen_widgets, 0xE), 0.5f, 0.825f);

    if (results_screen_state.f8 != 0) {
        mission = current_challenge_index;
        level = current_level % 20;
        if (*(s32*)((u8*)vendor_weapon_level_up(challenge_id_get_ntsc(level, mission)) + 0x14) != 0) {
            gui_element_set_text_ntsc(ui_id_offset(&results_screen_widgets, 0xE), text_get_ntsc(0x2F05));
            gui_element_set_text_ntsc(ui_id_offset(&results_screen_widgets, 0x2C), text_get_ntsc(0x2F05));
        } else if (((Elem *)((u8 *)level_progress + (((current_level - 1) % 20) * 0x304 + mission * 0xC)))->f9 == 1 &&
                   ((level == 1 && (mission == 0xF || mission == 0x17 || mission == 0x26 || mission == 0x27)) ||
                    (level != 1 && mission == D_003D1D40[level]))) {
            gui_element_set_text_ntsc(ui_id_offset(&results_screen_widgets, 0xE), text_get_ntsc(0x3472));
            gui_element_set_text_ntsc(ui_id_offset(&results_screen_widgets, 0x2C), text_get_ntsc(0x3472));
        } else {
            gui_element_set_text_ntsc(ui_id_offset(&results_screen_widgets, 0xE), text_get_ntsc(0x3473));
            gui_element_set_text_ntsc(ui_id_offset(&results_screen_widgets, 0x2C), text_get_ntsc(0x3473));
        }

        width = 0.0f;
        height = 0.0f;
        if (game_settings.fBD == 3) {
            gui_element_get_size(ui_id_offset(&results_screen_widgets, 0xE), &width, &height);
            gui_element_set_size_ntsc(ui_id_offset(&results_screen_widgets, 0xE), width * 0.625f, height * 0.625f);
        }

        if (is_online_game == 0 && D_0021EE58 == 1 && results_screen_state.f18 > results_screen_state.f14) {
            color = ui_player_get_color(1, 0);
        } else {
            color = ui_player_get_color(0, 0);
        }
        for (j = 0; j < 11; j++) {
            gui_element_set_color_ntsc(ui_id_offset(&results_screen_widgets, results_screen_tinted_elements[j]), color);
        }
        for (i = 0; i < 6; i++) {
            gui_element_set_color_ntsc(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[i].f4), 0x80404040);
            gui_element_set_visible_ntsc(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[i].f4), 0);
            gui_element_set_visible_ntsc(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[i].f0), 0);
        }

        results_screen_state.f84 = 0;
        results_screen_add_stat_row_ntsc(results_screen_state.fC, results_screen_format_time, 0x34, 0x255D);
        results_screen_add_stat_row_ntsc(results_screen_state.f14, results_screen_format_number, 0x32, (is_online_game == 0 && D_0021EE58 == 1) ? 0x3474 : 0x1336);

        if (is_online_game == 0 && D_0021EE58 == 1) {
            results_screen_add_stat_row_ntsc(results_screen_state.f18, results_screen_format_number, 0x32, 0x3475);
        }
        if (current_level % 20 != 0xF) {
            results_screen_add_stat_row_ntsc(results_screen_state.f24, results_screen_format_number_with_total, 0x33, 0x101);
        }

        results_screen_add_stat_row_ntsc(results_screen_state.f1C, results_screen_format_number, 0x30, 0x3476);
        if (results_screen_state.f20 != 0) {
            results_screen_add_stat_row_ntsc(results_screen_state.f20, results_screen_format_number, 0x31, 0x31DD);
        }

        results_screen_state.f164 = results_screen_state.f2C;
        if (results_screen_state.f178 != 0) {
            asset_cache_release_handle_ntsc(results_screen_state.f178);
        }

        if (results_screen_state.f164 != 0) {
            gui_element_set_text_ntsc(ui_id_offset(&results_screen_widgets, 0x2C), text_get_ntsc(0x2F06));
            results_screen_state.f178 = asset_cache_request(results_screen_rewards_image_asset, -1);
        } else if (is_online_game == 0 && D_0021EE58 == 1) {
            results_screen_state.f178 = asset_cache_request(results_screen_local_play_image_asset, -1);
        } else {
            results_screen_state.f178 = asset_cache_request(results_screen_default_image_asset, -1);
        }

        gui_image_set_source(ui_id_offset(&results_screen_widgets, 0x12), results_screen_state.f178);
        gui_element_set_image_index_ntsc(ui_id_offset(&results_screen_widgets, 0x12), 1);

        for (k = 0; k < results_screen_state.f164; k++) {
            func_00498C98(results_screen_state.f30 + k * 0x18);
        }

        switch (results_screen_state.f164) {
        case 1:
            results_screen_set_unlock_slot_ntsc(1, results_screen_state.f30);
            break;
        case 2:
            results_screen_set_unlock_slot_ntsc(0, results_screen_state.f30);
            results_screen_set_unlock_slot_ntsc(2, results_screen_state.f48);
            break;
        }
    } else {
        results_screen_state.f164 = 0;
        results_screen_state.f84 = 0;
        gui_element_set_color_ntsc(ui_id_offset(&results_screen_widgets, 0xE), 0x803050FF);
        gui_element_set_text_ntsc(ui_id_offset(&results_screen_widgets, 0xE), text_get_ntsc(0x2F09));
    }
}
