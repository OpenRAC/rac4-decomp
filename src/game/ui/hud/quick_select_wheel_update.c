/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    char pad0[0x18];
    u8 show_hint;
    char pad19[3];
    f32 pulse;
    char pad20[0xC];
    u8 f2C;
    char pad2D[0xB];
    f32 highlight[18];
    s32 selected_sector;
    char pad84[8];
    s32 page;
    char pad90[8];
    s32 dirty_flags;
    char pad9C[4];
    s32 center_timer;
    char padA4[0x14];
} QuickSelect;

typedef struct {
    char pad[0x2F10];
    s32 f2F10;
} Player;

extern QuickSelect quick_select[];
extern s32 quick_select_widgets;
extern s32 control_layout[];
extern s32 is_online_game;
extern s32 quick_select_sector_slots[];
extern s32 quick_select_page_items[][8];

extern s32 timer_tick(s32 *arg0);
extern f32 math_cos(f32);
extern f32 angle_wrap_floor(f32);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound(s32 arg0);
extern s32 ui_player_can_equip_weapon(s32, s32);
extern u32 ui_player_get_color(s32 a0, s32 a1);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 quick_select_get_stick_sector(void);
extern s32 gui_element_set_color(s32, s32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);

/* Updates the quick select wheel: highlights the entry chosen by the stick, equips on change,
   pulses the hint and fades each entry. */
void quick_select_wheel_update(void)
{
    s32 player = gui_context_current();
    QuickSelect *menu = &quick_select[player];
    s32 sector = quick_select_get_stick_sector();
    Player *hero = local_hero_get(player);
    s32 i;

    if (control_layout[hero->f2F10] != 0) {
        menu->f2C = 0x13;
    } else {
        menu->f2C = 0x15;
    }
    if (menu->show_hint != 0) {
        f32 v = menu->pulse + 0.02f;
        f32 r;
        v = v > 0.0f ? v : 0.0f;
        menu->pulse = v;
        r = math_cos(angle_wrap_floor(v * 6.282185f));
        r = lerp_float(0.0f, 1.0f, (r + 1.0f) * 0.5f);
        gui_element_set_alpha(ui_id_offset(&quick_select_widgets, 0x23), r);
    }
    if (sector != 4) {
        menu->center_timer = 100000000;
    } else if (timer_tick(&menu->center_timer) == 0) {
        sector = menu->selected_sector;
    }
    if (sector != menu->selected_sector) {
        if (ui_player_can_equip_weapon(player, quick_select_page_items[menu->page][quick_select_sector_slots[sector]]) != 0) {
            menu->selected_sector = sector;
            ui_play_sound(0x18);
            quick_select[player].dirty_flags |= 9;
        }
    }
    menu->highlight[menu->selected_sector] = 1.0f;
    for (i = 0; i < 9; i++) {
        if ((is_online_game == 1 && menu->page == is_online_game && i != menu->page && i != 4) ||
            (i != 4 && quick_select_page_items[menu->page][quick_select_sector_slots[i]] == 0)) {
            gui_element_set_color(ui_id_offset(&quick_select_widgets, i + 6), 0x80404040);
            gui_element_set_alpha(ui_id_offset(&quick_select_widgets, i + 6), 1.0f);
        } else {
            s32 h;
            if (menu->selected_sector != i) {
                math_approach_fraction(&menu->highlight[i], 0.0f, 0.1f, 0.05f);
            }
            h = ui_id_offset(&quick_select_widgets, i + 6);
            gui_element_set_color(h, ui_player_get_color(player, 0));
            gui_element_set_alpha(ui_id_offset(&quick_select_widgets, i + 6), menu->highlight[i]);
        }
    }
}
