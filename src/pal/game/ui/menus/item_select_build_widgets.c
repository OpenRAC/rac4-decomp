#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct ItemSelectMenu {
    s32 x0;
    s32 selected_item;
    s32 x8;
    s32 picture_image;
    s32 x10;
    s32 x14;
    s32 x18;
    u8 pad1C[0x48];
} ItemSelectMenu;

extern ItemSelectMenu item_select_screens[];
extern s32 item_select_gui;
extern s32 item_select_icon_widgets[];
extern u8 item_select_image_assets[];
extern u8 D_001CDB38[];
extern char item_select_blank_text[];
extern s32 gui_context_current_pal(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern void gui_set_page_root(s32, s32);
extern s32 ui_player_get_anim_frame(s32);
extern void gui_context_set_anim_frame(s32 *, s32, f32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_text_box_set_scroll_pal(s32, s32, s32, f32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 asset_cache_request_pal(void *, s32);
extern s32 gui_image_set_source_pal(s32, s32);
extern void ui_box_hide_pal(s32, s32);

/* Builds the item select screen's widgets: title texts, widget states and images. When the page
   field at 0x4 is negative it also sets one more image and clears two labels. */
void item_select_build_widgets(void)
{
    s32 ctx = gui_context_current_pal();
    ItemSelectMenu *p = &item_select_screens[ctx];
    s32 i;

    gui_layout_instantiate(&item_select_gui, 0x22, -1);
    gui_set_page_root(0xF, item_select_gui);
    gui_context_set_anim_frame(&item_select_gui, -1, ui_player_get_anim_frame(ctx));
    gui_element_set_text(ui_id_offset_pal(&item_select_gui, 0x24), text_get(0x2350));
    gui_element_set_text(ui_id_offset_pal(&item_select_gui, 0x23), text_get(0x237A));
    gui_text_box_set_options(ui_id_offset_pal(&item_select_gui, 0x26), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&item_select_gui, 0x26), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&item_select_gui, 0x26), 0xB4, 10, 0.00031f);
    for (i = 0; i < 12; i++) {
        gui_element_set_shadow(ui_id_offset_pal(&item_select_gui, item_select_icon_widgets[i]), 1);
    }
    gui_element_set_image_index(ui_id_offset_pal(&item_select_gui, 0x10), 1);
    p->x10 = asset_cache_request_pal(item_select_image_assets + 0xB8, -1);
    gui_image_set_source_pal(ui_id_offset_pal(&item_select_gui, 0x10), p->x10);
    gui_element_set_image_index(ui_id_offset_pal(&item_select_gui, 0xF), 1);
    if (p->selected_item < 0) {
        p->picture_image = asset_cache_request_pal(item_select_image_assets, -1);
        gui_image_set_source_pal(ui_id_offset_pal(&item_select_gui, 0xF), p->picture_image);
        ui_box_hide_pal(ctx, 0);
        gui_element_set_text(ui_id_offset_pal(&item_select_gui, 0x25), item_select_blank_text);
        gui_element_set_text(ui_id_offset_pal(&item_select_gui, 0x26), item_select_blank_text);
    }
    p->x14 = asset_cache_request_pal(D_001CDB38 + 8, -1);
    gui_element_set_image_index(ui_id_offset_pal(&item_select_gui, 1), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&item_select_gui, 1), p->x14);
    p->x18 = asset_cache_request_pal(D_001CDB38, -1);
    gui_element_set_image_index(ui_id_offset_pal(&item_select_gui, 0xE), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&item_select_gui, 0xE), p->x18);
}
