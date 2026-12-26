#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 vendor_menu_widgets;
extern s8 vendor_menu_prompt_text[];
extern s8 vendor_menu_prompt_format[];
extern s8 D_0030E500[];
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_set_page_root(s32 index, s32 handle);
extern void gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_box_set_scroll(u32 id, s32 a, s32 b, f32 value);

/* Creates the shop screen's widget group and sets its title, button prompt and scrolling
   description text. */
void vendor_menu_create_widgets(void)
{
    s32 other;
    s32 resource;
    s32 text;
    s32 label;
    s8 *format;
    s8 *buffer;

    gui_layout_instantiate(&vendor_menu_widgets, 0x2B, -1);
    gui_set_page_root(0xF, vendor_menu_widgets);
    resource = ui_id_offset(&vendor_menu_widgets, 0x15);
    text = text_get(0x2F2A);
    gui_element_set_text(resource, (const char *)text);
    other = ui_id_offset(&vendor_menu_widgets, 0x13);
    gui_element_set_text(other, (const char *)D_0030E500);
    buffer = vendor_menu_prompt_text;
    format = vendor_menu_prompt_format;
    label = text_get(0x234F);
    libc_sprintf(buffer, format, label, text_get(0x2350));
    other = ui_id_offset(&vendor_menu_widgets, 0x14);
    gui_element_set_text(other, (const char *)buffer);
    other = ui_id_offset(&vendor_menu_widgets, 0x11);
    gui_element_set_image_index(other, 0x7534);
    other = ui_id_offset(&vendor_menu_widgets, 0x17);
    gui_text_box_set_options(other, 1, 1, 1, 0, 0, 0, 0, 0);
    other = ui_id_offset(&vendor_menu_widgets, 0x17);
    gui_element_set_shadow(other, 1);
    other = ui_id_offset(&vendor_menu_widgets, 0x17);
    gui_text_box_set_scroll(other, 0xB4, 0xA, 0.00031f);
}
