#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x140];
    f32 f140;
    f32 f144;
    u8 pad148[0x5C];
    s32 held;
    u8 pad1A8[0xC];
    s32 f1B4;
} Pad;

typedef struct {
    u8 pad0[0x3BA];
    s16 input_lock_timer;
    u8 pad3BC[0x2210];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
    u8 pad2E24[0xDC];
    Pad *f2F00;
    u8 pad2F04[0xE6];
    u8 net_slot;
} Player;

typedef struct {
    s32 state;
    u8 pad4[8];
    f32 fade;
    f32 slide;
    f32 text_alpha;
    u8 pad18[0x134];
    s32 flags;
    u8 pad150[8];
    s32 selection_kind;
    u8 pad15C[8];
    s32 f164;
    s32 f168;
    s32 f16C;
} State;

typedef struct {
    u8 pad0[0x3D];
    u8 button_layout;
    u8 pad3E[0x1A2];
} Profile;

typedef struct {
    u8 pad0[0x24C8];
    s32 shown_level_mask;
} Progress;

typedef struct {
    u8 pad0[0x10];
    s32 text_id;
} Item;

extern State map_views[];
extern Profile mp_profiles[];
extern s32 D_0021DAC8[2];
extern s32 current_level;
extern s32 is_online_game;
extern Progress message_records;
extern s32 level_game_time_pal[];

extern s32 message_request_once_pal(s32, s32, s32);
extern s32 func_0045E850__pal(s32);
extern void ui_state_set(void *, s32);
extern f32 ui_value_approach(void *, s32);
extern void ui_player_set_lock_owner_pal(s32, s32, s32);
extern s32 ui_player_can_use_menu(s32, s32);
extern void ui_player_add_flags(s32, s32);
extern void ui_player_remove_flags(s32, s32);
extern void ui_play_sound(s32);
extern s32 func_0049B418(f32 *, f32);
extern void map_apply_panel_fade(void);
extern void map_selection_cancel(s32);
extern s32 map_mark_is_selectable(s32);
extern void map_selection_cursor_update(void);
extern s32 map_selection_move(s32);
extern void map_selection_finish(s32);
extern void map_view_update(s32);
extern void map_image_place(void);
extern void map_marks_draw(void);
extern void map_find_mark_at_cursor(void);
extern void map_frame_update(void);
extern void gui_id_base_clear(s32);
extern s32 gui_element_set_text_ntsc(s32, s32);
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_context_current_pal(void);
extern Player *local_hero_get_pal(s32);
extern s32 hero_vehicle_is_wrecked(void *);
extern Item *challenge_current_def_get(void);

/* Whether a bit of a word is set. */
static __inline__ s32 has(s32 word, s32 bit) {
    return word & bit;
}

/* Moves a fade towards its end; 0 once it is there. */
static __inline__ u8 fade(f32 *value, f32 target) {
    return func_0049B418(value, target);
}

/* Moves a value towards an end and returns what is left. */
static __inline__ f32 slide(f32 *value, s32 target) {
    return ui_value_approach(value, target);
}

/* The button layout in the profile of a seat. */
static __inline__ u8 style_of(s32 seat) {
    Profile *profile = &mp_profiles[D_0021DAC8[seat]];

    return profile->button_layout;
}

/* Runs the full-screen panel of the current player: its fades in and out, the buttons, and the parts that its flags ask to draw. */
void map_overlay_update(s32 arg0) {
    s32 index = gui_context_current_pal();
    Player *player = local_hero_get_pal(index);
    s32 button;

    if (player == 0 || player->f2F00 == 0) {
        return;
    }
    button = 0x500;
    map_views[index].flags |= 0xE;
    if (is_online_game == 1) {
        switch (style_of(player->net_slot)) {
        case 0:
            button = 0x100;
            break;
        case 1:
            button = 0x400;
            break;
        case 2:
            break;
        }
    }
    if (is_online_game == 1 && style_of(player->net_slot) == 1 &&
        !has(message_records.shown_level_mask, 1 << ((current_level - 1) % 20)) && level_game_time_pal[0] > 60000) {
        message_request_once_pal(0x2999, 0x310, 2);
    }
    switch (map_views[index].state) {
    case 0:
        if (!fade(&map_views[index].fade, 1.0f)) {
            ui_state_set(&map_views[index], 2);
        }
        map_apply_panel_fade();
        break;
    case 1:
        if (!fade(&map_views[index].fade, 0.0f)) {
            gui_id_base_clear(arg0);
        }
        map_apply_panel_fade();
        break;
    case 2:
        if ((player->f2F00->held & button) && ui_player_can_use_menu(index, 3) && !(player->health <= 0.0f)) {
            s32 kind = player->state;

            if (kind != 0x39 && kind != 0x68 && kind != 0x6A && kind != 0x76 && kind != 0x7A && kind != 0x7B &&
                kind != 0x7E && kind != 0x7F && kind != 0x94 && kind != 0x99 && hero_vehicle_is_wrecked(player) == 0) {
                if (((player->f2F00->held & 0x100) && (button & 0x100)) ||
                    (fabs_asm(player->f2F00->f144) <= 0.0f && fabs_asm(player->f2F00->f140) <= 0.0f)) {
                    ui_state_set(&map_views[index], 3);
                    if (is_online_game == 1 && style_of(player->net_slot) == 1) {
                        message_records.shown_level_mask |= 1 << ((current_level - 1) % 20);
                    }
                }
            }
        }
        break;
    case 3:
        ui_play_sound(5);
        if (map_views[index].fade < 1.0f) {
            map_views[index].fade = 1.0f;
            map_apply_panel_fade();
        }
        ui_player_add_flags(index, 8);
        if (map_views[index].selection_kind != -1) {
            ui_player_add_flags(index, 0x10);
        }
        ui_state_set(&map_views[index], 4);
    case 4:
        map_views[index].flags |= 1;
        if (slide(&map_views[index].slide, 1) == 0.0f) {
            if (is_online_game != 1) {
                Item *item = challenge_current_def_get();

                if (item != 0 && item->text_id != 0) {
                    gui_element_set_text_ntsc(0x70011, func_0045E850__pal(item->text_id));
                } else {
                    gui_element_set_text_ntsc(0x70011, 0);
                }
                map_views[index].text_alpha = 0.0f;
                gui_element_set_alpha(0x70011, map_views[index].text_alpha);
            }
            if (map_views[index].selection_kind != -1) {
                ui_state_set(&map_views[index], 6);
            } else {
                ui_state_set(&map_views[index], 5);
            }
        }
        break;
    case 6:
        player->input_lock_timer = 30;
        ui_player_set_lock_owner_pal(index, 30, 3);
        map_views[index].flags |= 0x10;
        if (map_mark_is_selectable(map_views[index].f16C) == 0 && map_selection_move(0x2000) == 0 && map_selection_move(0x4000) == 0 &&
            map_selection_move(0x8000) == 0 && map_selection_move(0x1000) == 0) {
            map_views[index].f16C = -1;
        }
        if (ui_player_can_use_menu(index, 3)) {
            if (player->f2F00->f1B4 & 0x10) {
                if (!(map_views[index].f164 & 1)) {
                    map_selection_cancel(index);
                }
            } else if (player->f2F00->f1B4 & 0x20) {
                if (!(map_views[index].f164 & 2)) {
                    map_selection_finish(-1);
                }
            } else if (player->f2F00->f1B4 & 0x40) {
                if (map_views[index].f16C >= 0) {
                    map_selection_finish(map_views[index].f16C);
                }
            } else if (player->f2F00->held & 0xF000) {
                if (map_selection_move(player->f2F00->held & 0xF000)) {
                    ui_play_sound(0);
                }
            }
        }
        break;
    case 5:
        if (is_online_game != 1) {
            message_request_once_pal(0x30AD, 0x6E7, 2);
            if (map_views[index].text_alpha < 1.0f) {
                map_views[index].text_alpha = fmin_asm(map_views[index].text_alpha + 0.15f, 1.0f);
                gui_element_set_alpha(0x70011, map_views[index].text_alpha);
            }
        }
        if ((player->f2F00->held & button) && ui_player_can_use_menu(index, 3)) {
            if (((player->f2F00->held & 0x100) && (button & 0x100)) ||
                (fabs_asm(player->f2F00->f144) <= 0.0f && fabs_asm(player->f2F00->f140) <= 0.0f)) {
                ui_state_set(&map_views[index], 7);
            }
        }
        break;
    case 7:
        ui_play_sound(6);
        ui_player_remove_flags(index, 0x18);
        ui_state_set(&map_views[index], 8);
    case 8:
        map_views[index].flags |= 1;
        if (is_online_game != 1 && map_views[index].text_alpha > 0.0f) {
            map_views[index].text_alpha = fmax_asm(map_views[index].text_alpha - 0.15f, 0.0f);
            gui_element_set_alpha(0x70011, map_views[index].text_alpha);
        }
        if (slide(&map_views[index].slide, 0) == 0.0f) {
            ui_state_set(&map_views[index], 2);
        }
        break;
    }
    if (map_views[index].flags & 0x20) {
        map_find_mark_at_cursor();
    }
    if (map_views[index].flags & 1) {
        map_frame_update();
    }
    if (map_views[index].flags & 2) {
        map_view_update(0);
    }
    if (map_views[index].flags & 4) {
        map_image_place();
    }
    if (map_views[index].flags & 8) {
        map_marks_draw();
    }
    if (map_views[index].flags & 0x10) {
        map_selection_cursor_update();
    }
    map_views[index].flags = 0;
}
