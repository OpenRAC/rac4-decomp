#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad000[0x1A0];
    s32 held;
    s32 pressed;
} Pad;

typedef struct {
    u8 pad0000[0x3BA];
    s16 input_lock_timer;
    u8 pad03BC[0x402 - 0x3BC];
    s16 f402;
    u8 pad0404[0x2318 - 0x404];
    s32 weapon_id;
    u8 pad231C[0x26E4 - 0x231C];
    u8 *inventory;
    u8 pad26E8[0x2F00 - 0x26E8];
    Pad *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
} Player;

typedef struct {
    s32 state;
    s32 hold_timer;
    u8 f8;
    u8 pad09[0x20 - 9];
    u8 f20;
    u8 pad21[0x28 - 0x21];
    s32 f28;
    u8 pad2C[0x30 - 0x2C];
    f32 open_amount;
    u8 pad34[0x68 - 0x34];
    f32 f68;
    u8 pad6C[0x80 - 0x6C];
    s32 selected_sector;
    u8 pad84[4];
    f32 f88;
    s32 f8C;
    u8 pad90[8];
    s32 flags;
    f32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8[3];
    u8 fB4;
    u8 padB5[3];
} Panel;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad0C[0x1C - 0xC];
} Request;

extern s32 timer_tick_pal(s32 *);
extern s32 game_state_request(s32, s32, s32, s32, s32);
extern s32 game_state_request_previous(s32, s32);
extern void ui_state_set(Panel *, s32);
extern s32 func_004977A0(Panel *);
extern s32 ui_player_get_layout_forward(s32);
extern s32 ui_player_get_weapon_override_forward(s32);
extern void ui_play_sound(s32);
extern s32 ui_player_can_equip_weapon(s32, s32);
extern s32 ui_player_try_equip_weapon(s32, s32);
extern s32 func_0049B418(f32 *, f32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void quick_select_update_visibility(void);
extern s64 hero_can_open_weapon_panel(Player *);
extern s32 hero_weapon_panel_button_down(Player *, s32);
extern void recent_weapons_shuffle_current(s32, s32);
extern void quick_select_pulse_text_colors(void);
extern void quick_select_apply_fade(void);
extern s32 quick_select_get_highlighted_weapon(void);
extern s32 recent_weapons_count_current(void);
extern s32 *weapon_current_slot(s32);
extern void quick_select_name_update(void);
extern void quick_select_name_fade(void);
extern void quick_select_ammo_update(void);
extern void quick_select_xp_bar_update(void);
extern void quick_select_update_weapon_slots(void);
extern void quick_select_update_recent_slots(void);
extern void quick_select_update_override_blend(void);
extern void quick_select_apply_center_fade(void);
extern void quick_select_wheel_update(void);
extern void quick_select_slide_update(void);
extern void gui_id_base_clear(s32 *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_alpha_pal(s32, f32);
extern s32 gui_context_current_pal(void);
extern Player *local_hero_get_pal(s32);
extern void hero_cancel_weapon_action(Player *);
extern s32 weapon_get_level_pal(u8 *, s32);
extern s32 weapon_get_omega_mod(u8 *, s32);

extern s32 control_layout[];
extern u8 quick_select_pauses_game[];
extern s32 recent_weapons[][3];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 quick_select_widgets_pal;
extern u8 quick_select_ammo_refresh_requested;
extern Panel quick_select_pal[];
extern Request prompt_slots[];

/* Asks for what the player gets while he holds the button. */
static __inline__ void ask(Player *player) {
    if (player->pad->held & 0x10) {
        if (prompt_slots[player->player_index].f0 == 0x12 || prompt_slots[player->player_index].f0 == 0) {
            prompt_slots[player->player_index].f0 = 0x12;
            prompt_slots[player->player_index].f8 = 2;
        }
    }
}

/* Puts the player's weapon away while he holds the button. */
static __inline__ void put_away(Player *player) {
    if (player->pad->held & 0x10) {
        player->input_lock_timer = 3;
        hero_cancel_weapon_action(player);
    }
}

/* Marks parts of a panel to be drawn anew. */
static __inline__ void mark(s32 index, s32 flags) {
    quick_select_pal[index].flags |= flags;
}

/* Closes the panel's list. */
static __inline__ void close(Panel *panel, s32 index) {
    ui_play_sound(0x19);
    panel->selected_sector = 4;
    panel->fA0 = 0;
    mark(index, 8);
    ui_state_set(panel, 8);
}

/* Runs the weapon panel of the player on the screen: opens, turns and closes its list and draws the parts that changed. */
void quick_select_update(s32 *moby) {
    s32 index = gui_context_current_pal();
    Panel *panel = &quick_select_pal[index];
    Player *player = local_hero_get_pal(index);
    s32 i;

    switch (panel->state) {
    case 0:
        if (!(u8)func_0049B418(&panel->open_amount, 1.0f))
            ui_state_set(panel, 2);
        quick_select_apply_fade();
        break;
    case 1:
        if (!(u8)func_0049B418(&panel->open_amount, 0.0f))
            gui_id_base_clear(moby);
        quick_select_apply_fade();
        break;
    case 2: {
            s32 use;

            if (func_004977A0(panel)) {
                panel->selected_sector = 4;
                panel->fA0 = 0;
                panel->f20 = 0;
                mark(index, 9);
            }
            if (hero_can_open_weapon_panel(player)) {
                use = 0;
                if (hero_weapon_panel_button_down(player, 1)) {
                    use = 1;
                } else if (hero_weapon_panel_button_down(player, 0)) {
                    use = 1;
                    panel->f20 = use;
                }
                if (use) {
                    if (panel->f28 != 0) {
                        panel->f28 = 0;
                        ui_player_try_equip_weapon(index, *weapon_current_slot(index));
                        panel->f20 = 0;
                    } else {
                        ask(player);
                        mark(index, 0x20);
                        ui_state_set(panel, 3);
                    }
                }
            }
            break;
        }
    case 3:
        ask(player);
        if (func_004977A0(panel))
            panel->hold_timer = 8;
        if (!hero_can_open_weapon_panel(player)) {
            ui_state_set(panel, 2);
        } else if (!hero_weapon_panel_button_down(player, 0)) {
            if (panel->f20 == 0) {
                if (player->weapon_id != 1) {
                    recent_weapons_shuffle_current(recent_weapons_count_current(), 1);
                    if (is_online_game == 0 && D_0021EE58 == 1 && !ui_player_can_equip_weapon(index, recent_weapons[index][0]))
                        recent_weapons_shuffle_current(recent_weapons_count_current(), 1);
                }
                if (!(is_online_game == 0 && D_0021EE58 == 1) || ui_player_can_equip_weapon(index, recent_weapons[index][0])) {
                    if (ui_player_try_equip_weapon(index, recent_weapons[index][0]))
                        ui_play_sound(14);
                }
            }
            ui_state_set(panel, 2);
        } else if (timer_tick_pal(&panel->hold_timer)) {
            ui_play_sound(0x17);
            if (is_online_game == 0 && D_0021EE58 == 0 && quick_select_pauses_game[0] != 0)
                game_state_request(4, 1, 13, 0, 0);
            mark(index, 0x24);
            panel->f8C = 0;
            ui_state_set(panel, 4);
        }
        break;
    case 4:
        ask(player);
        panel->fB4 = 1;
        player->f402 = 2;
        if (!hero_can_open_weapon_panel(player)) {
            close(panel, index);
        } else if (!hero_weapon_panel_button_down(player, 0)) {
            s32 weapon = quick_select_get_highlighted_weapon();

            if (player->weapon_id != weapon) {
                ui_player_try_equip_weapon(index, weapon);
                mark(index, 1);
            }
            close(panel, index);
        } else {
            if (panel->f88 == 0.0f)
                mark(index, 4);
            panel->f88 += 0.24000001f;
            if (panel->f88 >= 1.0f) {
                panel->f88 = 1.0f;
                mark(index, 8);
                ui_state_set(panel, 5);
            }
        }
        mark(index, 0x30);
        break;
    case 5:
        ask(player);
        player->f402 = 2;
        if (!hero_can_open_weapon_panel(player)) {
            close(panel, index);
        } else if (!hero_weapon_panel_button_down(player, 0)) {
            s32 weapon = quick_select_get_highlighted_weapon();

            if (player->weapon_id != weapon) {
                ui_player_try_equip_weapon(index, weapon);
                mark(index, 1);
            }
            close(panel, index);
        } else if (control_layout[player->player_index] == 0 ? player->pad->pressed & 8 : player->pad->pressed & 0x80) {
            ui_play_sound(0x15);
            panel->selected_sector = 4;
            panel->fA0 = 0;
            panel->f8C = (panel->f8C + 1) % 2;
            ui_state_set(panel, 6);
        } else {
            put_away(player);
            if (ui_player_get_layout_forward(index) == 4 && quick_select_get_highlighted_weapon()) {
                (quick_select_pal + index)->f68 = 5.0f;
                gui_element_set_visible(ui_id_offset_pal(&quick_select_widgets_pal, 0x2F), 1);
                gui_element_set_alpha_pal(ui_id_offset_pal(&quick_select_widgets_pal, 0x2F), 1.0f);
            }
            mark(index, 0x20);
        }
        break;
    case 6:
        ask(player);
        put_away(player);
        if (func_004977A0(panel))
            panel->hold_timer = 2;
        timer_tick_pal(&panel->hold_timer);
        if (panel->hold_timer <= 0) {
            mark(index, 0x24);
            ui_state_set(panel, 7);
        }
        break;
    case 7:
        ask(player);
        put_away(player);
        if (func_004977A0(panel))
            panel->hold_timer = 2;
        timer_tick_pal(&panel->hold_timer);
        if (panel->hold_timer <= 0) {
            mark(index, 9);
            ui_state_set(panel, 5);
        }
        break;
    case 8:
        ask(player);
        panel->fB4 = 0;
        if (hero_can_open_weapon_panel(player) && hero_weapon_panel_button_down(player, 0)) {
            ui_play_sound(0x17);
            ui_state_set(panel, 4);
        } else {
            if (panel->f88 == 1.0f)
                mark(index, 8);
            panel->f88 -= 0.24000001f;
            if (panel->f88 <= 0.0f) {
                s32 shut = 1;

                if (is_online_game == 0 && D_0021EE58 == 0 && quick_select_pauses_game[0] != 0) {
                    if (game_state_request_previous(0, 0))
                        shut = 0;
                }
                mark(index, 4);
                panel->f88 = 0.0f;
                if (shut)
                    ui_state_set(panel, 2);
            }
        }
        mark(index, 0x10);
        break;
    }
    mark(index, 0x240);
    if (ui_player_get_layout_forward(index) == 4 && panel->f68 > 0.0f)
        mark(index, 2);
    if (panel->f9C != ui_player_get_weapon_override_forward(index))
        mark(index, 0x80);
    for (i = 0; i < 3; i++) {
        s32 weapon = recent_weapons[index][i];
        s32 kind;

        if (i == 0)
            weapon = quick_select_get_highlighted_weapon();
        kind = weapon_get_level_pal(player->inventory, weapon);
        if (panel->fA8[i] != kind) {
            panel->fA8[i] = kind;
            mark(index, 9);
        }
    }
    if (is_online_game == 1) {
        s32 ammo = weapon_get_omega_mod(player->inventory, player->weapon_id);

        if (panel->fA4 != ammo) {
            panel->fA4 = ammo;
            mark(index, 8);
        }
        if (quick_select_ammo_refresh_requested != 0) {
            quick_select_ammo_refresh_requested = 0;
            mark(index, 8);
        }
    }
    if (quick_select_pal[index].flags & 0x10)
        quick_select_slide_update();
    if (quick_select_pal[index].flags & 0x20)
        quick_select_wheel_update();
    if (quick_select_pal[index].flags & 1)
        quick_select_name_update();
    if (quick_select_pal[index].flags & 2)
        quick_select_name_fade();
    if (quick_select_pal[index].flags & 0x40)
        quick_select_ammo_update();
    if (quick_select_pal[index].flags & 0x200)
        quick_select_xp_bar_update();
    if (quick_select_pal[index].flags & 4)
        quick_select_update_weapon_slots();
    if (quick_select_pal[index].flags & 8)
        quick_select_update_recent_slots();
    if (quick_select_pal[index].flags & 0x80)
        quick_select_update_override_blend();
    if (quick_select_pal[index].flags & 0x100)
        quick_select_apply_center_fade();
    quick_select_update_visibility();
    quick_select_pulse_text_colors();
    quick_select_pal[index].flags = 0;
}
