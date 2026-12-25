/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    char pad0[0x18];
    u8 f18;
    char pad19[3];
    f32 f1C;
    char pad20[0xC];
    u8 f2C;
    char pad2D[0xB];
    f32 f38[18];
    s32 f80;
    char pad84[8];
    s32 f8C;
    char pad90[8];
    s32 flags;
    char pad9C[4];
    s32 fA0;
    char padA4[0x14];
} Type1;

typedef struct {
    char pad[0x2F10];
    s32 f2F10;
} Type2;

extern Type1 quick_select[];
extern s32 D_00221650;
extern s32 control_layout[];
extern s32 is_online_game;
extern s32 D_003D1738[];
extern s32 D_003D17A0[][8];

extern s32 timer_tick(s32 *arg0);
extern f32 math_cos(f32);
extern f32 func_00453BA0(f32);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_00497980(s32 arg0);
extern s32 func_00498158(s32, s32);
extern u32 func_004989C0(s32 a0, s32 a1);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004A8600(void);
extern s32 gui_element_set_color(s32, s32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);

/* Updates the quick select wheel: highlights the entry chosen by the stick, equips on change,
   pulses the hint and fades each entry. */
void func_004A9568(void)
{
    s32 player = gui_context_current();
    Type1 *menu = &quick_select[player];
    s32 sector = func_004A8600();
    Type2 *hero = local_hero_get(player);
    s32 i;

    if (control_layout[hero->f2F10] != 0) {
        menu->f2C = 0x13;
    } else {
        menu->f2C = 0x15;
    }
    if (menu->f18 != 0) {
        f32 v = menu->f1C + 0.02f;
        f32 r;
        v = v > 0.0f ? v : 0.0f;
        menu->f1C = v;
        r = math_cos(func_00453BA0(v * 6.282185f));
        r = lerp_float(0.0f, 1.0f, (r + 1.0f) * 0.5f);
        gui_element_set_alpha(ui_id_offset(&D_00221650, 0x23), r);
    }
    if (sector != 4) {
        menu->fA0 = 100000000;
    } else if (timer_tick(&menu->fA0) == 0) {
        sector = menu->f80;
    }
    if (sector != menu->f80) {
        if (func_00498158(player, D_003D17A0[menu->f8C][D_003D1738[sector]]) != 0) {
            menu->f80 = sector;
            func_00497980(0x18);
            quick_select[player].flags |= 9;
        }
    }
    menu->f38[menu->f80] = 1.0f;
    for (i = 0; i < 9; i++) {
        if ((is_online_game == 1 && menu->f8C == is_online_game && i != menu->f8C && i != 4) ||
            (i != 4 && D_003D17A0[menu->f8C][D_003D1738[i]] == 0)) {
            gui_element_set_color(ui_id_offset(&D_00221650, i + 6), 0x80404040);
            gui_element_set_alpha(ui_id_offset(&D_00221650, i + 6), 1.0f);
        } else {
            s32 h;
            if (menu->f80 != i) {
                math_approach_fraction(&menu->f38[i], 0.0f, 0.1f, 0.05f);
            }
            h = ui_id_offset(&D_00221650, i + 6);
            gui_element_set_color(h, func_004989C0(player, 0));
            gui_element_set_alpha(ui_id_offset(&D_00221650, i + 6), menu->f38[i]);
        }
    }
}
