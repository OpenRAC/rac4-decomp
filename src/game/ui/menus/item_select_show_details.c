#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct ItemSelectMenu {
    s32 f0;
    s32 selected_item;
    s32 dirty_flags;
    s32 picture_image;
    u8 _p10[0x54];
} ItemSelectMenu;

typedef struct ImageAsset {
    s32 f0;
    s32 f4;
} ImageAsset;

extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void asset_cache_release_handle(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 item_select_get_item_name(s32 arg0);
extern s32 item_select_get_item_description(s32 arg0);
extern s32 item_select_get_preview_page(s32 arg0);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 gui_image_set_source(u32 id, u32 value);
extern ImageAsset item_select_image_assets[];
extern s32 item_select_gui;
extern ItemSelectMenu item_select_screens[];

/* Shows the name, description and picture of the selected item and clears dirty bit 1. */
void item_select_show_details(void) {
    ItemSelectMenu *e = &item_select_screens[gui_context_current()];
    ImageAsset *d;

    if (e->selected_item < 0) {
        return;
    }
    gui_element_set_text(ui_id_offset(&item_select_gui, 0x25), (const char *)item_select_get_item_description(e->selected_item));
    gui_element_set_text(ui_id_offset(&item_select_gui, 0x26), (const char *)item_select_get_item_name(e->selected_item));
    d = &item_select_image_assets[item_select_get_preview_page(e->selected_item)];
    if (e->picture_image != 0) {
        asset_cache_release_handle(e->picture_image);
        e->picture_image = 0;
    }
    e->picture_image = asset_cache_request(d, -1);
    gui_image_set_source(ui_id_offset(&item_select_gui, 0xF), e->picture_image);
    e->dirty_flags &= ~1;
}
