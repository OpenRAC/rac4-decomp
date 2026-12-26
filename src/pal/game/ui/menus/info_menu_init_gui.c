#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    u8 prefix[0x10];
    u32 first;
    u32 second;
} State;

extern u8 info_menus[];
extern char info_menu_prompt_text[];
extern const char info_menu_row_format[];
extern u8 D_001CDB38[];
extern s32 info_menu_gui;
extern s32 gui_context_current_pal(void);
extern s32 gui_layout_instantiate(s32 *, s32 templateId, s32 context);
extern s32 gui_set_page_root(s32 type, s32 group);
extern const char *text_get(s32 id);
extern s32 libc_sprintf(char *destination, const char *format, ...);
extern s32 ui_id_offset_pal(s32 *group, s32 index);
extern s32 gui_element_set_text(s32 handle, const char *text);
extern u32 asset_cache_request_pal(void *descriptor, s32 sector);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern s32 gui_image_set_source_pal(u32 handle, u32 resource);
extern s32 gui_text_box_set_options(u32 handle, s32 a, s32 b, s32 c, s32 d,
                         s32 e, s32 f, s32 g, s32 h);
extern s32 gui_element_set_shadow(u32 handle, s32 enabled);
extern s32 gui_text_box_set_scroll_pal(u32 handle, s32 angle, s32 steps, f32 rate);

/* Instantiates layout 0x34 for the description screen, sets its title, prompts and two pictures,
   and sets up its scrolling text box. */
void info_menu_init_gui(void)
{
    s32 player = gui_context_current_pal();
    State *page = (State *)((u32)info_menus + (u32)player * 0x114u);
    char *destination;
    const char *format;
    const char *first;
    const char *second;
    s32 handle;
    u32 descriptor;

    gui_layout_instantiate(&info_menu_gui, 0x34, -1);
    gui_set_page_root(15, info_menu_gui);
    destination = info_menu_prompt_text;
    format = info_menu_row_format;
    first = text_get(0x3265);
    second = text_get(0x2350);
    libc_sprintf(destination, format, first, second);
    gui_element_set_text(ui_id_offset_pal(&info_menu_gui, 8), destination);
    handle = ui_id_offset_pal(&info_menu_gui, 7);
    gui_element_set_text(handle, text_get(0x3264));
    descriptor = (u32)D_001CDB38;
    page->first = asset_cache_request_pal((void *)descriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&info_menu_gui, 1), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&info_menu_gui, 1), page->first);
    page->second = asset_cache_request_pal((void *)(descriptor + 0x6F0u), -1);
    gui_element_set_image_index(ui_id_offset_pal(&info_menu_gui, 0), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&info_menu_gui, 0), page->second);
    gui_element_set_image_index(ui_id_offset_pal(&info_menu_gui, 2), 1);
    gui_text_box_set_options(ui_id_offset_pal(&info_menu_gui, 6), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&info_menu_gui, 6), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&info_menu_gui, 6), 360, 10, 0.00031f);
}
