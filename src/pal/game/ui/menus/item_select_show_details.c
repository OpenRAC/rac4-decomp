#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    s32 mode, selection, flags, handle;
    u8 tail[0x54];
} State;
extern State item_select_screens[];
extern u8 item_select_image_assets[];
extern s32 item_select_gui;
extern s32 gui_context_current_pal(void), ui_id_offset_pal(s32 *, s32), gui_element_set_text(s32, const char *), item_select_get_preview_page(s32), asset_cache_request_pal(const void *, s32), gui_image_set_source_pal(s32, s32);
extern const char *item_select_get_item_description(s32), *item_select_get_item_name(s32);
extern void asset_cache_release_handle(s32);
/* Shows the name, description and picture of the selected item and clears dirty bit 1. */
void item_select_show_details(void)
{
    State *p = item_select_screens + gui_context_current_pal();
    if (p->selection >= 0) {
        s32 handle;
        u8 *icon;
        handle = ui_id_offset_pal(&item_select_gui, 0x25);
        gui_element_set_text(handle, item_select_get_item_description(p->selection));
        handle = ui_id_offset_pal(&item_select_gui, 0x26);
        gui_element_set_text(handle, item_select_get_item_name(p->selection));
        icon = item_select_image_assets + item_select_get_preview_page(p->selection) * 8;
        if (p->handle) {
            asset_cache_release_handle(p->handle);
            p->handle = 0;
        }
        p->handle = asset_cache_request_pal(icon, -1);
        gui_image_set_source_pal(ui_id_offset_pal(&item_select_gui, 15), p->handle);
        p->flags &= ~1;
    }
}
