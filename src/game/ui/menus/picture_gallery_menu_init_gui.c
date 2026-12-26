#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_text(u32, const char *);
extern void gui_element_set_image_index(s32, u16);
extern s32 gui_set_page_root(s32 index, s32 handle);

extern s32 picture_gallery_menu_gui;
extern s8 picture_gallery_menu_prompt_text[];
extern s8 picture_gallery_menu_row_format[];

/* Instantiates layout 0x37 for the 34-entry picture screen and sets its title, prompt and
   picture widget. */
void picture_gallery_menu_init_gui(void) {
    s32 temp_s0;
    s32 temp_s2;
    s8 *buf;
    s8 *fmt;

    gui_layout_instantiate(&picture_gallery_menu_gui, 0x37, -1);
    gui_set_page_root(0xF, picture_gallery_menu_gui);
    temp_s0 = ui_id_offset(&picture_gallery_menu_gui, 3);
    gui_element_set_text(temp_s0, (const char *)text_get(0x31D4));
    buf = picture_gallery_menu_prompt_text;
    fmt = picture_gallery_menu_row_format;
    temp_s2 = text_get(0x3265);
    libc_sprintf(buf, fmt, temp_s2, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&picture_gallery_menu_gui, 2), (const char *)buf);
    gui_element_set_image_index(ui_id_offset(&picture_gallery_menu_gui, 4), 1);
}
