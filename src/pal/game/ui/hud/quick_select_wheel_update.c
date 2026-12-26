/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    u8 pad0[0x18];
    u8 x18;
    u8 pad19[3];
    f32 x1C;
    u8 pad20[0xC];
    u8 x2C;
    u8 pad2D[0xB];
    f32 x38[9];
    u8 pad5C[0x24];
    s32 x80;
    u8 pad84[8];
    s32 x8C;
    u8 pad90[8];
    s32 x98;
    u8 pad9C[4];
    s32 xA0;
    u8 padA4[0x14];
} State;

typedef struct {
    u8 pad0[0x2F10];
    s32 x2F10;
} Player;

extern State quick_select_pal[];
extern s32 control_layout[];
extern s32 quick_select_sector_slots[];
extern s32 quick_select_page_items[][8];
extern s32 quick_select_widgets_pal;
extern s32 is_online_game;

extern s32 gui_context_current_pal(void);
extern s32 quick_select_get_stick_sector(void);
extern Player *local_hero_get_pal(s32);
extern f32 angle_wrap_floor(f32);
extern f32 math_cos(f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_alpha_pal(s32, f32);
extern s32 gui_element_set_color(s32, u32);
extern s32 timer_tick_pal(s32 *);
extern s32 ui_player_can_equip_weapon(s32, s32);
extern void ui_play_sound(s32);
extern f32 math_approach_fraction_pal(f32 *, f32, f32, f32);
extern u32 ui_player_get_color_pal(s32, s32);

/* Updates the quick select wheel: highlights the entry chosen by the stick, equips on change,
   pulses the hint and fades each entry. */
void quick_select_wheel_update(void) {
    s32 idx;
    State *s;
    s32 dir;
    Player *p;
    f32 t;
    f32 a;
    s32 i;
    s32 h;

    idx = gui_context_current_pal();
    s = (State *)((u32)quick_select_pal + (u32)idx * 0xB8);
    dir = quick_select_get_stick_sector();
    p = local_hero_get_pal(idx);
    if (control_layout[p->x2F10] != 0) {
        s->x2C = 0x13;
    } else {
        s->x2C = 0x15;
    }
    if (s->x18 != 0) {
        a = 0.0f;
        t = MAX(a, s->x1C + 0.02f);
        s->x1C = t;
        t = math_cos(angle_wrap_floor(t * 6.28218508f));
        a = lerp_float_pal(a, 1.0f, (t + 1.0f) * 0.5f);
        gui_element_set_alpha_pal(ui_id_offset_pal(&quick_select_widgets_pal, 0x23), a);
    }
    if (dir != 4) {
        s->xA0 = 100000000;
    } else if (timer_tick_pal(&s->xA0) == 0) {
        dir = s->x80;
    }
    if (dir != s->x80) {
        if (ui_player_can_equip_weapon(idx, quick_select_page_items[s->x8C][quick_select_sector_slots[dir]]) != 0) {
            s->x80 = dir;
            ui_play_sound(0x18);
            quick_select_pal[idx].x98 |= 9;
        }
    }
    s->x38[s->x80] = 1.0f;
    for (i = 0; i < 9; i++) {
        if ((is_online_game == 1 && s->x8C == 1 && i != s->x8C && i != 4) ||
            (i != 4 && quick_select_page_items[s->x8C][quick_select_sector_slots[i]] == 0)) {
            gui_element_set_color(ui_id_offset_pal(&quick_select_widgets_pal, i + 6), 0x80404040);
            gui_element_set_alpha_pal(ui_id_offset_pal(&quick_select_widgets_pal, i + 6), 1.0f);
        } else {
            if (s->x80 != i) {
                math_approach_fraction_pal(&s->x38[i], 0.0f, 0.1f, 0.05f);
            }
            h = ui_id_offset_pal(&quick_select_widgets_pal, i + 6);
            gui_element_set_color(h, ui_player_get_color_pal(idx, 0));
            gui_element_set_alpha_pal(ui_id_offset_pal(&quick_select_widgets_pal, i + 6), s->x38[i]);
        }
    }
}
