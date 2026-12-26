#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0, f4, f8, subtitle_text, f10, description_text, f18, picture_index;
} VendorItem;
typedef struct {
    s32 a, b;
    VendorItem *data;
    char tail[12];
} Item;
typedef struct {
    char pad[0x34];
    Item *items;
    char gap[0x18];
    s32 count, index;
} List;
typedef struct {
    s32 f0;
    s32 flags;
    char pad8[0x1304];
    List list;
    char pad1364[0x28];
    s32 image;
} VendorMenu;
typedef struct {
    s32 a, b;
} Desc;
extern VendorMenu vendor_menu;
extern s32 vendor_menu_widgets;
extern Desc vendor_menu_item_image_assets[];
extern Desc vendor_menu_empty_image_asset[];
extern char vendor_menu_empty_text[];
extern s32 text_get(s32);
extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void asset_cache_release_handle(s32 arg0);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern void ui_list_get_selected_rect(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(u32, s32), gui_element_set_text(u32, const char *);
extern s32 gui_image_set_source(u32 id, u32 value);

static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}

/* Refreshes the selection panel widgets for the current list entry. */
void vendor_menu_refresh_preview(void)
{
    f32 x, y, z, w;
    List *list = &vendor_menu.list;
    if (list->count) {
        VendorItem *data = selected(list)->data;
        if (data->subtitle_text) {
            gui_element_set_visible(ui_id_offset(&vendor_menu_widgets, 0x17), 1);
            gui_element_set_visible(ui_id_offset(&vendor_menu_widgets, 0x16), 1);
            gui_element_set_text(ui_id_offset(&vendor_menu_widgets, 0x17), (const char *)text_get(data->subtitle_text));
        } else {
            gui_element_set_visible(ui_id_offset(&vendor_menu_widgets, 0x17), 0);
            gui_element_set_visible(ui_id_offset(&vendor_menu_widgets, 0x16), 0);
        }
        gui_element_set_text(ui_id_offset(&vendor_menu_widgets, 0x12), (const char *)text_get(data->description_text));
        ui_list_get_selected_rect(&vendor_menu.list, &x, &y, &z, &w);
        ui_box_set_rect(0, 0, 0, x, y, z, w);
        if (vendor_menu.image) {
            asset_cache_release_handle(vendor_menu.image);
            vendor_menu.image = 0;
        }
        vendor_menu.image = asset_cache_request(&vendor_menu_item_image_assets[data->picture_index], -1);
        gui_image_set_source(ui_id_offset(&vendor_menu_widgets, 4), vendor_menu.image);
    } else {
        gui_element_set_text(ui_id_offset(&vendor_menu_widgets, 0x12), (const char *)text_get(0x2F29));
        gui_element_set_text(ui_id_offset(&vendor_menu_widgets, 0x17), vendor_menu_empty_text);
        if (vendor_menu.image) {
            asset_cache_release_handle(vendor_menu.image);
            vendor_menu.image = 0;
        }
        vendor_menu.image = asset_cache_request(vendor_menu_empty_image_asset, -1);
        gui_image_set_source(ui_id_offset(&vendor_menu_widgets, 4), vendor_menu.image);
    }
    vendor_menu.flags &= ~2;
}
