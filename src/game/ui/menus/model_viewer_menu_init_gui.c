#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct ModelViewerMenu {
    u8 pad[0x150];
    s32 second_image_handle;
    s32 first_image_handle;
    u8 tail[0x10];
} ModelViewerMenu;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern char *text_get(s32);
extern s32 ui_player_get_anim_frame(u32 i);
extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern void gui_context_set_anim_frame(s32 *group, s32 a, f32 value);
extern s32 gui_element_set_text(u32, const char *);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 gui_set_page_root(s32 index, s32 handle);
extern s32 gui_image_set_source(u32 id, u32 value);

extern s8 model_viewer_menu_row_format[];
extern s32 menu_image_assets[];
extern s32 model_viewer_menu_gui;
extern s8 model_viewer_menu_prompt_text[];
extern ModelViewerMenu model_viewer_menus[];

/* Instantiates layout 0x39 for the model viewer, sets its labels and prompts and requests its
   pictures. */
void model_viewer_menu_init_gui(void) {
    s32 player;
    ModelViewerMenu *page;
    char *a;
    s32 widget;
    s8 *dst;
    s8 *fmt;

    player = gui_context_current();
    page = &model_viewer_menus[player];
    gui_layout_instantiate(&model_viewer_menu_gui, 0x39, -1);
    gui_set_page_root(0xF, model_viewer_menu_gui);
    gui_context_set_anim_frame(&model_viewer_menu_gui, -1, (f32)ui_player_get_anim_frame(player));
    dst = model_viewer_menu_prompt_text;
    fmt = model_viewer_menu_row_format;
    a = text_get(0x3265);
    libc_sprintf(dst, fmt, a, text_get(0x2350));
    widget = ui_id_offset(&model_viewer_menu_gui, 6);
    gui_element_set_text(widget, text_get(0x2350));
    gui_element_set_color(ui_id_offset(&model_viewer_menu_gui, 6), 0x80808080);
    widget = ui_id_offset(&model_viewer_menu_gui, 5);
    gui_element_set_text(widget, text_get(0x3273));
    gui_element_set_color(ui_id_offset(&model_viewer_menu_gui, 5), 0x80808080);
    widget = ui_id_offset(&model_viewer_menu_gui, 0xB);
    gui_element_set_text(widget, text_get(0x3240));
    widget = ui_id_offset(&model_viewer_menu_gui, 0xF);
    gui_element_set_text(widget, text_get(0x3241));
    widget = ui_id_offset(&model_viewer_menu_gui, 0xD);
    gui_element_set_text(widget, text_get(0x3242));
    widget = ui_id_offset(&model_viewer_menu_gui, 0xE);
    gui_element_set_text(widget, text_get(0x3243));
    page->first_image_handle = asset_cache_request(menu_image_assets, -1);
    gui_element_set_image_index(ui_id_offset(&model_viewer_menu_gui, 3), 1);
    gui_image_set_source(ui_id_offset(&model_viewer_menu_gui, 3), page->first_image_handle);
    page->second_image_handle = asset_cache_request(menu_image_assets + 2, -1);
    gui_element_set_image_index(ui_id_offset(&model_viewer_menu_gui, 1), 1);
    gui_image_set_source(ui_id_offset(&model_viewer_menu_gui, 1), page->second_image_handle);
    gui_element_set_image_index(ui_id_offset(&model_viewer_menu_gui, 4), 1);
}
