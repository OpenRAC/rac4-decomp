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
extern s32 ui_player_get_anim_frame(s32 i);
extern s32 ui_palette_get_color(s32 a, s32 b);
extern s32 ui_id_offset(s32 *group, s32 index);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern void gui_context_set_anim_frame(s32 *group, s32 a, f32 value);
extern s32 gui_element_set_shadow(s32 id, s32 enabled);
extern s32 gui_element_set_text(s32 id, void *text);
extern s32 gui_element_set_color(s32 id, s32 value);
extern s32 gui_element_set_image_index(s32 id, s32 amount);
extern s32 gui_set_page_root(s32 index, s32 handle);

s32 save_menu_mode = -1; /* retail value */
extern s8 save_select_title_format[];
extern Type1 save_select_slot_widgets[];
extern s32 save_select_gui;
extern s8 save_select_title_text[];

/* Builds the save slot screen: title, the save or load heading, and the four picture widgets. */
void save_select_init(void) {
    s32 i;

    gui_layout_instantiate(&save_select_gui, 0x24, -1);
    gui_set_page_root(0xF, save_select_gui);
    gui_context_set_anim_frame(&save_select_gui, -1, (f32)ui_player_get_anim_frame(0));
    libc_sprintf(save_select_title_text, save_select_title_format, text_get(0x234F), text_get(0x2350));
    gui_element_set_text(ui_id_offset(&save_select_gui, 0x25), save_select_title_text);
    if (save_menu_mode == 1) {
        gui_element_set_text(ui_id_offset(&save_select_gui, 0x26), text_get(0x2398));
    } else {
        gui_element_set_text(ui_id_offset(&save_select_gui, 0x26), text_get(0x2399));
    }
    for (i = 0; i < 4; i++) {
        gui_element_set_image_index(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].f18), 0x7547);
        gui_element_set_color(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].f18), ui_palette_get_color(4, 3));
        gui_element_set_shadow(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].f18), 1);
    }
}
