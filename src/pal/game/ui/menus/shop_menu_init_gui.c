#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 shop_menu_widgets;
extern char shop_menu_prompt_text[];
extern const char shop_menu_row_format[];
extern const char D_0031CD30[];
extern void gui_layout_instantiate(s32 *, s32, s32);
extern void gui_set_page_root(s32, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern void gui_element_set_image_index(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_element_set_shadow(s32, s32);
extern void gui_text_box_set_scroll_pal(s32, f32, s32, s32);

/* Builds the widgets of the shop screen: layout 0x2D with its title, button prompts and
   scrolling description box. */
void shop_menu_init_gui(void)
{
    s32 other;
    s32 resource;
    const char *text;
    const char *label;
    const char *format;
    char *buffer;

    gui_layout_instantiate(&shop_menu_widgets, 0x2D, -1);
    gui_set_page_root(0xF, shop_menu_widgets);
    resource = ui_id_offset_pal(&shop_menu_widgets, 0x15);
    text = text_get(0x2F2A);
    gui_element_set_text(resource, text);
    other = ui_id_offset_pal(&shop_menu_widgets, 0x13);
    gui_element_set_text(other, D_0031CD30);
    buffer = shop_menu_prompt_text;
    format = shop_menu_row_format;
    label = text_get(0x234F);
    libc_sprintf(buffer, format, label, text_get(0x2350));
    other = ui_id_offset_pal(&shop_menu_widgets, 0x14);
    gui_element_set_text(other, buffer);
    other = ui_id_offset_pal(&shop_menu_widgets, 0x11);
    gui_element_set_image_index(other, 0x7534);
    other = ui_id_offset_pal(&shop_menu_widgets, 0x17);
    gui_text_box_set_options(other, 1, 1, 1, 0, 0, 0, 0, 0);
    other = ui_id_offset_pal(&shop_menu_widgets, 0x17);
    gui_element_set_shadow(other, 1);
    other = ui_id_offset_pal(&shop_menu_widgets, 0x17);
    gui_text_box_set_scroll_pal(other, 0.00031f, 0xB4, 0xA);
}
