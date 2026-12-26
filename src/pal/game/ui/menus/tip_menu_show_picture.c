#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    const char *label;
    s32 icon;
} Data;
typedef struct {
    u8 prefix[8];
    Data *data;
    u8 suffix[12];
} Item;
typedef struct {
    u8 prefix[0x34];
    Item *items;
    u8 gap[0x18];
    s32 count, index;
} List;
typedef struct {
    s32 a, b, flags;
    s32 handle;
    u8 gap[0x200];
    List list;
} State;
extern u8 tip_menu_screens[], tip_menu_picture_assets[];
extern s32 tip_menu_gui;
extern s32 gui_context_current_pal(void), asset_cache_request_pal(const void *, s32), ui_id_offset_pal(s32 *, s32), gui_image_set_source_pal(s32, s32);
extern void asset_cache_release_handle(s32);
static inline s32 count(List *list)
{
    return list->count;
}
static inline Item *selected(List *list)
{
    if (list->index < 0)
        return NULL;
    return (Item *)((u32)list->items + (u32)list->index * 24);
}
/* Loads and shows the picture of the selected tip, then clears dirty bit 2. */
void tip_menu_show_picture(void)
{
    State *state = (State *)((u32)tip_menu_screens + (u32)gui_context_current_pal() * 0x280);
    if (count(&state->list) > 0) {
        Data *tip = selected(&state->list)->data;
        const void *resource = (void *)((u32)tip_menu_picture_assets + ((u32)tip->icon << 3));
        if (state->handle) {
            asset_cache_release_handle(state->handle);
            state->handle = 0;
        }
        state->handle = asset_cache_request_pal(resource, -1);
        gui_image_set_source_pal(ui_id_offset_pal(&tip_menu_gui, 3), state->handle);
    }
    state->flags &= ~2;
}
