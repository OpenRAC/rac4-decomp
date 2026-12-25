#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    u8 _p0[0x18];
    s32 f18;
    u8 _p1C[0x4];
} Type1;

extern s32 libc_sprintf(void *dst, void *fmt, ...);
extern void *text_get(s32 id);
extern s32 func_00497848(s32 i);
extern s32 func_00498918(s32 a, s32 b);
extern s32 ui_id_offset(s32 *group, s32 index);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern void func_00501730(s32 *group, s32 a, f32 value);
extern s32 gui_element_set_shadow(s32 id, s32 enabled);
extern s32 gui_element_set_text(s32 id, void *text);
extern s32 gui_element_set_color(s32 id, s32 value);
extern s32 gui_element_set_image_index(s32 id, s32 amount);
extern s32 func_00505B70(s32 index, s32 handle);

s32 save_menu_mode = -1; /* retail value */
extern s8 D_0021FA78[];
extern Type1 D_003D2618[];
extern s32 save_select_gui;
extern s8 D_0030E598[];

/* Builds the save slot screen: title, the save or load heading, and the four picture widgets. */
void func_004CB440(void) {
    s32 i;

    func_00501638(&save_select_gui, 0x24, -1);
    func_00505B70(0xF, save_select_gui);
    func_00501730(&save_select_gui, -1, (f32)func_00497848(0));
    libc_sprintf(D_0030E598, D_0021FA78, text_get(0x234F), text_get(0x2350));
    gui_element_set_text(ui_id_offset(&save_select_gui, 0x25), D_0030E598);
    if (save_menu_mode == 1) {
        gui_element_set_text(ui_id_offset(&save_select_gui, 0x26), text_get(0x2398));
    } else {
        gui_element_set_text(ui_id_offset(&save_select_gui, 0x26), text_get(0x2399));
    }
    for (i = 0; i < 4; i++) {
        gui_element_set_image_index(ui_id_offset(&save_select_gui, D_003D2618[i].f18), 0x7547);
        gui_element_set_color(ui_id_offset(&save_select_gui, D_003D2618[i].f18), func_00498918(4, 3));
        gui_element_set_shadow(ui_id_offset(&save_select_gui, D_003D2618[i].f18), 1);
    }
}
