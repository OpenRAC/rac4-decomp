#include "pal/menu_flow.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 caption, icon, image;
} Row;
typedef struct {
    u8 unknown0[8];
    u32 icon;
    u32 color;
    s32 image;
    s32 label;
} Item;
typedef struct {
    u32 unknown0, sectorCount;
} Resource;
extern Row results_screen_unlock_elements[];
extern s32 results_screen_widgets;
extern Resource unlock_image_assets[];
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_visible(u32, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(s32, u32);
extern void asset_cache_release_handle(s32);
extern s32 asset_cache_request_pal(Resource *, s32);
extern s32 gui_image_set_source_pal(u32, u32);

static inline u32 address(u32 base, u32 offset)
{
    return base + offset;
}

/* Fills one unlock slot of the results screen with the item's name, icon, color and picture. */
void results_screen_set_unlock_slot(s32 slot, Item *item)
{
    u32 offset = (u32)slot * 12;
    s32 *caption_element = (s32 *)address(offset, (u32)results_screen_unlock_elements);
    s32 *icon_element;
    s32 *image_element;
    s32 *loaded_image;
    u32 handle;

    gui_element_set_visible(ui_id_offset_pal(&results_screen_widgets, *caption_element), 1);
    icon_element = (s32 *)address(offset, address((u32)results_screen_unlock_elements, 4));
    gui_element_set_visible(ui_id_offset_pal(&results_screen_widgets, *icon_element), 1);
    handle = ui_id_offset_pal(&results_screen_widgets, *caption_element);
    gui_element_set_text(handle, text_get(item->label));
    gui_element_set_color(ui_id_offset_pal(&results_screen_widgets, *icon_element), item->color);
    gui_element_set_image_index(ui_id_offset_pal(&results_screen_widgets, *icon_element), item->icon);
    image_element = (s32 *)address(offset, address((u32)results_screen_unlock_elements, 8));
    gui_element_set_visible(ui_id_offset_pal(&results_screen_widgets, *image_element), 1);
    loaded_image = (s32 *)address((u32)slot << 2, address((u32)&results_screen_state, 0x168));
    if (*loaded_image)
        asset_cache_release_handle(*loaded_image);
    *loaded_image = asset_cache_request_pal((Resource *)((u32)unlock_image_assets + ((u32)item->image << 3)), -1);
    gui_element_set_image_index(ui_id_offset_pal(&results_screen_widgets, *image_element), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&results_screen_widgets, *image_element), *loaded_image);
}
