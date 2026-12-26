#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Player Player;
typedef struct {
    u8 pad[0x3C];
    void (*set_state)(Player *, s32, s32, s32, s32);
} HeroMethods;
struct Player {
    u8 pad0[0x14];
    HeroMethods *vt;
    u8 pad18[0x25CC - 0x18];
    s32 state;
    u8 pad25D0[0x2F10 - 0x25D0];
    s32 slot;
};

extern s32 text_get(s32);
extern s32 index_step_previous(s32 *current, s32 count, void *predicate);
extern s32 index_step_next(s32 *current, s32 count, void *predicate);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void controls_tab_update_invert_pitch(s32 arg0);
extern void controls_tab_update_invert_yaw(s32 arg0);
extern void controls_tab_update_turn_speed(s32 arg0);
extern s32 gui_element_set_text(u32, s32);
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32 arg0);

extern s32 control_layout[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 D_0021EE18;
extern s32 controls_tab_layout_element_id[];
extern s32 controls_tab_layout_label_text_ids[][13];
extern s32 options_menu_page;
s32 D_0021F840 = 0;
s32 controls_tab_layout_text_ids[2] = { 0x2F1B, 0x2F19 };

/* Redraws the controls tab for the current player: steps the layout by the sign of its argument,
   sets the layout name, the 13 labels and the option rows, and calls the hero's +0x3C method
   unless the hero is in state 0x31 or 0x98. */
void controls_tab_refresh(s32 step)
{
    s32 player;
    Player *hero;
    s32 character;
    s32 i;
    s32 *q;
    s32 s;
    s32 t;

    player = gui_context_current();
    hero = local_hero_get((is_online_game == 0 && D_0021EDD8 == 1) ? (D_0021F840 != 1) : player);
    character = hero->slot;
    if (step > 0) {
        index_step_next(&control_layout[character], 3, 0);
        ui_play_sound(0x10);
    } else if (step < 0) {
        index_step_previous(&control_layout[character], 3, 0);
        ui_play_sound(0x10);
    }
    t = ui_id_offset(&options_menu_page, controls_tab_layout_element_id[0]);
    gui_element_set_text(t, text_get(controls_tab_layout_text_ids[control_layout[character]]));
    q = controls_tab_layout_label_text_ids[control_layout[character]];
    for (i = 0; i < 13; i++) {
        s = ui_id_offset(&options_menu_page, i + 0xB4);
        gui_element_set_text(s, text_get(*q++));
    }
    if (is_online_game == 0 && D_0021EDD8 == 0) {
        s = ui_id_offset(&options_menu_page, 0xB6);
        gui_element_set_text(s, text_get(0x3163));
    } else if (is_online_game == 0 && D_0021EDD8 == 1) {
        s = ui_id_offset(&options_menu_page, 0xB6);
        gui_element_set_text(s, text_get(0x3164));
    } else {
        s = ui_id_offset(&options_menu_page, 0xB6);
        gui_element_set_text(s, text_get(0x3165));
    }
    controls_tab_update_invert_yaw(0);
    controls_tab_update_invert_pitch(0);
    controls_tab_update_turn_speed(0);
    if (D_0021EE18 == 0 && hero->state != 0x31 && hero->state != 0x98) {
        hero->vt->set_state(hero, 0, 1, 0, 1);
    }
}
