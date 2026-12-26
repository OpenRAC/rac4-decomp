/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Tri004B4348;

typedef struct {
    s32 f0;
    s32 f4;
} Pair004B4348;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
} Elem004B4348; /* 0xC */

typedef struct {
    Elem004B4348 items[0x40];
    s32 pad300;
} Table004B4348; /* 0x304 */

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 mission_time;
    u8 pad10[4];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[4];
    s32 new_reward_count;
    u8 rewards[0x18];
    u8 f48[0x18];
    u8 pad60[0x24];
    s32 row_count;
    u8 pad88[0xDC];
    s32 reward_count;
    u8 pad168[0x10];
    s32 mission_image;
} ResultsScreen;

typedef struct {
    u8 pad0[0xBD];
    u8 language;
} GameSettings;

extern ResultsScreen results_screen_state;
extern Tri004B4348 results_screen_unlock_elements[3];
extern void* results_screen_widgets;
extern GameSettings game_settings;
extern s32 current_challenge_index;
extern Table004B4348 level_progress[];
extern s32 D_003D1CD0[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 current_level;
extern s32 results_screen_tinted_elements[11];
extern Pair004B4348 results_screen_stat_rows[6];
extern u8 results_screen_rewards_image_asset[];
extern u8 results_screen_default_image_asset[];
extern u8 results_screen_local_play_image_asset[];

void mission_results_get(s32*);
void* ui_id_offset(void*, s32);
s32 gui_element_set_visible(void*, s32);
s32 gui_element_set_shadow(void*, s32);
s32 gui_element_set_size(void*, f32, f32);
s32 gui_element_set_position(void*, f32, f32);
s32 challenge_id_get(s32, s32);
void* challenge_def_get(s32);
s32 text_get(s32);
s32 gui_element_set_text(void*, s32);
s32 ui_player_get_color(s32, s32);
s32 gui_element_set_color(void*, s32);
void results_screen_format_time(void);
void results_screen_format_number(void);
void results_screen_format_number_with_total(void);
void results_screen_add_stat_row(s32, void*, s32, s32);
void asset_cache_release_handle(s32);
s32 asset_cache_request(void*, s32);
s32 gui_image_set_source(void*, s32);
s32 gui_element_set_image_index(void*, s32);
void mission_rewards_copy(void*);
void results_screen_set_unlock_slot(s32, void*);

/* Builds the results screen from the mission statistics: headline, player colors, stat rows and
   unlock slots, or a single message when there is no result. */
void results_screen_setup(void) {
    s32 i;
    s32 m;
    s32 mission;
    s32 level;
    s32 color;
    s32 a0;
    s32 a3;
    s32 j;
    s32 k;

    mission_results_get(&results_screen_state.f8);
    for (m = 0; m < 3; m++) {
        gui_element_set_visible(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f4), 0);
        gui_element_set_shadow(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f4), 1);
        gui_element_set_visible(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f0), 0);
        gui_element_set_shadow(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f0), 1);
        gui_element_set_visible(ui_id_offset(&results_screen_widgets, results_screen_unlock_elements[m].f8), 0);
    }

    gui_element_set_size(ui_id_offset(&results_screen_widgets, 0xE), 0.75f, 0.75f);
    gui_element_set_position(ui_id_offset(&results_screen_widgets, 0xE), 0.5f, 0.825f);
    if (game_settings.language == 3) {
        gui_element_set_size(ui_id_offset(&results_screen_widgets, 0xE), 0.7f, 0.7f);
    }

    if (results_screen_state.f8 != 0) {
        mission = current_challenge_index;
        level = current_level % 20;
        if (*(s32*)((u8*)challenge_def_get(challenge_id_get(level, mission)) + 0x14) != 0) {
            gui_element_set_text(ui_id_offset(&results_screen_widgets, 0xE), text_get(0x2F05));
            gui_element_set_text(ui_id_offset(&results_screen_widgets, 0x2C), text_get(0x2F05));
        } else if (((Elem004B4348 *)((u8 *)level_progress + (((current_level - 1) % 20) * 0x304 + mission * 0xC)))->f9 == 1 &&
                   ((level == 1 && (mission == 0xF || mission == 0x17 || mission == 0x26 || mission == 0x27)) ||
                    (level != 1 && mission == D_003D1CD0[level]))) {
            gui_element_set_text(ui_id_offset(&results_screen_widgets, 0xE), text_get(0x3472));
            gui_element_set_text(ui_id_offset(&results_screen_widgets, 0x2C), text_get(0x3472));
        } else {
            gui_element_set_text(ui_id_offset(&results_screen_widgets, 0xE), text_get(0x3473));
            gui_element_set_text(ui_id_offset(&results_screen_widgets, 0x2C), text_get(0x3473));
        }

        if (is_online_game == 0 && D_0021EDD8 == 1 && results_screen_state.f18 > results_screen_state.f14) {
            color = ui_player_get_color(1, 0);
        } else {
            color = ui_player_get_color(0, 0);
        }
        for (j = 0; j < 11; j++) {
            gui_element_set_color(ui_id_offset(&results_screen_widgets, results_screen_tinted_elements[j]), color);
        }
        for (i = 0; i < 6; i++) {
            gui_element_set_color(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[i].f4), 0x80404040);
            gui_element_set_visible(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[i].f4), 0);
            gui_element_set_visible(ui_id_offset(&results_screen_widgets, results_screen_stat_rows[i].f0), 0);
        }

        results_screen_state.row_count = 0;
        results_screen_add_stat_row(results_screen_state.mission_time, results_screen_format_time, 0x34, 0x255D);
        results_screen_add_stat_row(results_screen_state.f14, results_screen_format_number, 0x32, (is_online_game == 0 && D_0021EDD8 == 1) ? 0x3474 : 0x1336);

        if (is_online_game == 0 && D_0021EDD8 == 1) {
            results_screen_add_stat_row(results_screen_state.f18, results_screen_format_number, 0x32, 0x3475);
        }
        if (current_level % 20 != 0xF) {
            results_screen_add_stat_row(results_screen_state.f24, results_screen_format_number_with_total, 0x33, 0x101);
        }

        results_screen_add_stat_row(results_screen_state.f1C, results_screen_format_number, 0x30, 0x3476);
        if (results_screen_state.f20 != 0) {
            results_screen_add_stat_row(results_screen_state.f20, results_screen_format_number, 0x31, 0x31DD);
        }

        results_screen_state.reward_count = results_screen_state.new_reward_count;
        if (results_screen_state.mission_image != 0) {
            asset_cache_release_handle(results_screen_state.mission_image);
        }

        if (results_screen_state.reward_count != 0) {
            gui_element_set_text(ui_id_offset(&results_screen_widgets, 0x2C), text_get(0x2F06));
            results_screen_state.mission_image = asset_cache_request(results_screen_rewards_image_asset, -1);
        } else if (is_online_game == 0 && D_0021EDD8 == 1) {
            results_screen_state.mission_image = asset_cache_request(results_screen_local_play_image_asset, -1);
        } else {
            results_screen_state.mission_image = asset_cache_request(results_screen_default_image_asset, -1);
        }

        gui_image_set_source(ui_id_offset(&results_screen_widgets, 0x12), results_screen_state.mission_image);
        gui_element_set_image_index(ui_id_offset(&results_screen_widgets, 0x12), 1);

        for (k = 0; k < results_screen_state.reward_count; k++) {
            mission_rewards_copy(results_screen_state.rewards + k * 0x18);
        }

        switch (results_screen_state.reward_count) {
        case 1:
            results_screen_set_unlock_slot(1, results_screen_state.rewards);
            break;
        case 2:
            results_screen_set_unlock_slot(0, results_screen_state.rewards);
            results_screen_set_unlock_slot(2, results_screen_state.f48);
            break;
        }
    } else {
        results_screen_state.reward_count = 0;
        results_screen_state.row_count = 0;
        gui_element_set_color(ui_id_offset(&results_screen_widgets, 0xE), 0x803050FF);
        gui_element_set_text(ui_id_offset(&results_screen_widgets, 0xE), text_get(0x2F09));
    }
}

