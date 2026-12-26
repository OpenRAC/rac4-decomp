#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_sprintf(char *buf, const char *fmt, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_visible(u32, s32);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_set_page_root(s32 index, s32 handle);
extern void gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_box_set_scroll(u32 id, s32 a, s32 b, f32 value);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern char skin_menu_three_part_format[];
extern char skin_menu_two_part_format[];
extern s32 skin_menu_widgets;
extern char skin_menu_prompt_text[];
extern char D_00322F10[];

/* Instantiates layout 0x2D for the skin screen and sets its title, button prompts, scrolling
   description and, in split screen, a player hint. */
void skin_menu_init_gui(void) {
    s32 id;

    gui_layout_instantiate(&skin_menu_widgets, 0x2D, -1);
    gui_set_page_root(0xF, skin_menu_widgets);
    id = ui_id_offset(&skin_menu_widgets, 0x15);
    gui_element_set_text(id, (const char *)text_get(0x139E));
    gui_element_set_text(ui_id_offset(&skin_menu_widgets, 0x13), D_00322F10);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        char *fmt = skin_menu_three_part_format;
        s32 a = text_get(0x3468);
        s32 b = text_get(0x234F);
        libc_sprintf(skin_menu_prompt_text, fmt, a, b, text_get(0x2350));
    } else {
        char *fmt = skin_menu_two_part_format;
        s32 b = text_get(0x234F);
        libc_sprintf(skin_menu_prompt_text, fmt, b, text_get(0x2350));
    }
    gui_element_set_text(ui_id_offset(&skin_menu_widgets, 0x14), skin_menu_prompt_text);
    gui_element_set_image_index(ui_id_offset(&skin_menu_widgets, 0x11), 0x7546);
    gui_text_box_set_options(ui_id_offset(&skin_menu_widgets, 0x17), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&skin_menu_widgets, 0x17), 1);
    gui_text_box_set_scroll(ui_id_offset(&skin_menu_widgets, 0x17), 0xB4, 0xA, 0.00031f);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        id = ui_id_offset(&skin_menu_widgets, 0x18);
        gui_element_set_text(id, (const char *)text_get(0x301A));
        gui_element_set_visible(ui_id_offset(&skin_menu_widgets, 0x18), 1);
    }
}
