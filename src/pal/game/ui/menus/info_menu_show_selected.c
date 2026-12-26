#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct Data {
    const char *label;
    s32 icon;
} Data;
typedef struct Item {
    u8 pad[8];
    Data *data;
    u8 tail[12];
} Item;
typedef struct List {
    u8 pad[0x34];
    Item *items;
    u8 gap[0x18];
    s32 count, index;
} List;
typedef struct State {
    s32 a, b, flags, handle;
    u8 pad[0x98];
    List list;
    u8 tail[0x14];
} State;
extern State info_menus[];
extern u8 info_menu_picture_assets[];
extern s32 info_menu_gui;
extern s32 gui_context_current_pal(void), asset_cache_request_pal(const void *, s32), ui_id_offset_pal(s32 *, s32), gui_image_set_source_pal(s32, s32), gui_element_set_text(s32, const char *);
extern void asset_cache_release_handle(s32);
static inline s32 count(List *l)
{
    return l->count;
}
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return (Item *)((u32)l->items + (u32)l->index * 24);
}
/* Loads the picture of the selected entry and shows its text in the text box, then clears dirty
   bit 2. */
void info_menu_show_selected(void)
{
    State *page = (State *)((u32)info_menus + (u32)gui_context_current_pal() * 0x114);
    if (count(&page->list) > 0) {
        Data *entry = selected(&page->list)->data;
        if (page->handle) {
            asset_cache_release_handle(page->handle);
            page->handle = 0;
        }
        page->handle = asset_cache_request_pal(info_menu_picture_assets + entry->icon * 8, -1);
        gui_image_set_source_pal(ui_id_offset_pal(&info_menu_gui, 2), page->handle);
        gui_element_set_text(ui_id_offset_pal(&info_menu_gui, 6), entry->label);
    }
    page->flags &= ~2;
}
