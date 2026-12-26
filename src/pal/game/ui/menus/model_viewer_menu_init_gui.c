#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 model_viewer_menu_gui;
extern char model_viewer_menus[];
extern char model_viewer_menu_prompt_text[];
extern const char model_viewer_menu_row_format[];
extern char D_001CDB38[];
extern char D_001CDB40[];

extern s32 gui_context_current_pal(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern void gui_set_page_root(s32, s32);
extern s32 ui_player_get_anim_frame(s32);
extern void gui_context_set_anim_frame(s32 *, s32, f32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 ui_id_offset_pal(const s32 *, s32);
extern s32 gui_element_set_text(u32, const char *);
extern void gui_element_set_color(s32, u32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_text_box_set_scroll_pal(s32, f32, s32, s32);
extern s32 asset_cache_request_pal(void *, s32);
extern void gui_element_set_image_index(s32, s32);
extern void gui_image_set_source_pal(s32, s32);

void model_viewer_menu_init_gui(void)
{
    s32 index = gui_context_current_pal();
    s32 *record = (s32 *)(index * 0x168 + (s32)model_viewer_menus);
    s32 other;
    const char *label;
    char *buffer;
    const char *format;
    char *resource;

    gui_layout_instantiate(&model_viewer_menu_gui, 0x39, -1);
    gui_set_page_root(0xF, model_viewer_menu_gui);
    gui_context_set_anim_frame(&model_viewer_menu_gui, -1, (f32)ui_player_get_anim_frame(index));

    buffer = model_viewer_menu_prompt_text;
    format = model_viewer_menu_row_format;
    label = text_get(0x3265);
    libc_sprintf(buffer, format, label, text_get(0x2350));
    other = ui_id_offset_pal(&model_viewer_menu_gui, 6);
    gui_element_set_text(other, text_get(0x2350));
    other = ui_id_offset_pal(&model_viewer_menu_gui, 6);
    gui_element_set_color(other, 0x80808080);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 5);
    gui_element_set_text(other, text_get(0x3273));
    other = ui_id_offset_pal(&model_viewer_menu_gui, 5);
    gui_element_set_color(other, 0x80808080);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 0x11);
    gui_text_box_set_options(other, 1, 1, 1, 0, 0, 0, 0, 0);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 0x11);
    gui_text_box_set_scroll_pal(other, 0.0005f, 0x5A, 0xA);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 0xB);
    gui_element_set_text(other, text_get(0x3240));
    other = ui_id_offset_pal(&model_viewer_menu_gui, 0xF);
    gui_element_set_text(other, text_get(0x3241));
    other = ui_id_offset_pal(&model_viewer_menu_gui, 0xD);
    gui_element_set_text(other, text_get(0x3242));
    other = ui_id_offset_pal(&model_viewer_menu_gui, 0xE);
    gui_element_set_text(other, text_get(0x3243));

    resource = D_001CDB38;
    record[0x55] = asset_cache_request_pal(resource, -1);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 3);
    gui_element_set_image_index(other, 1);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 3);
    gui_image_set_source_pal(other, record[0x55]);
    record[0x54] = asset_cache_request_pal(resource + 8, -1);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 1);
    gui_element_set_image_index(other, 1);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 1);
    gui_image_set_source_pal(other, record[0x54]);
    other = ui_id_offset_pal(&model_viewer_menu_gui, 4);
    gui_element_set_image_index(other, 1);
}
