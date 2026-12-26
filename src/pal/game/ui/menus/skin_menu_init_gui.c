#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 skin_menu_widgets;
extern s32 is_online_game, D_0021EE58;
extern char D_00322F10[];
extern char skin_menu_prompt_text[];
extern const char skin_menu_three_part_format[], skin_menu_two_part_format[];
extern s32 gui_layout_instantiate(s32 *, s32, s32);
extern s32 gui_set_page_root(s32, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(s32, const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 gui_element_set_image_index(s32, u32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_text_box_set_scroll_pal(u32, s32, s32, f32);
extern s32 gui_element_set_visible(s32, s32);

/* Instantiates layout 0x2D for the skin screen and sets its title, button prompts, scrolling
   description and, in split screen, a player hint. */
void skin_menu_init_gui(void)
{
    s32 handle;
    gui_layout_instantiate(&skin_menu_widgets, 0x2D, -1);
    gui_set_page_root(15, skin_menu_widgets);
    handle = ui_id_offset_pal(&skin_menu_widgets, 21);
    gui_element_set_text(handle, text_get(0x139E));
    gui_element_set_text(ui_id_offset_pal(&skin_menu_widgets, 19), D_00322F10);
    if (is_online_game == 0 && D_0021EE58 == 1) {
        const char *format = skin_menu_three_part_format;
        char *destination = skin_menu_prompt_text;
        const char *first, *second, *third;
        first = text_get(0x3468);
        second = text_get(0x234F);
        third = text_get(0x2350);
        libc_sprintf(destination, format, first, second, third);
    } else {
        const char *format = skin_menu_two_part_format;
        char *destination = skin_menu_prompt_text;
        const char *first, *second;
        first = text_get(0x234F);
        second = text_get(0x2350);
        libc_sprintf(destination, format, first, second);
    }
    gui_element_set_text(ui_id_offset_pal(&skin_menu_widgets, 20), skin_menu_prompt_text);
    gui_element_set_image_index(ui_id_offset_pal(&skin_menu_widgets, 17), 0x7546);
    gui_text_box_set_options(ui_id_offset_pal(&skin_menu_widgets, 23), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&skin_menu_widgets, 23), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&skin_menu_widgets, 23), 180, 10, 0.00031f);
    if (is_online_game == 0 && D_0021EE58 == 1) {
        s32 label = ui_id_offset_pal(&skin_menu_widgets, 24);
        gui_element_set_text(label, text_get(0x301A));
        gui_element_set_visible(ui_id_offset_pal(&skin_menu_widgets, 24), 1);
    }
}
