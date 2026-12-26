#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    s32 a, b, label, icon;
} Data;
typedef struct {
    s32 a, b;
    Data *data;
    u8 tail[12];
} Item;
typedef struct {
    u8 pad[0x34];
    Item *items;
    u8 gap[0x1C];
    s32 index;
} List;
typedef struct {
    s32 mode, a, flags;
    u8 gap[4];
    s32 handle;
    u8 pad[0xDC];
    List list;
    u8 tail[0x14];
} State;
extern State picture_list_screens[];
extern s32 picture_list_gui;
extern u8 picture_list_entry_image_assets[];
extern s32 gui_context_current_pal(void), ui_id_offset_pal(s32 *, s32), gui_element_set_text(s32, const char *), asset_cache_request_pal(const void *, s32), gui_image_set_source_pal(s32, s32);
extern const char *text_get(s32);
extern void asset_cache_release_handle(s32);
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Shows the text and picture of the selected entry and clears dirty bit 2. */
void picture_list_show_selected(void)
{
    State *p = picture_list_screens + gui_context_current_pal();
    Data *d = selected(&p->list)->data;
    s32 handle = ui_id_offset_pal(&picture_list_gui, 16);
    u8 *icon;
    gui_element_set_text(handle, text_get(d->label));
    icon = picture_list_entry_image_assets + d->icon * 8;
    if (p->handle) {
        asset_cache_release_handle(p->handle);
        p->handle = 0;
    }
    p->handle = asset_cache_request_pal(icon, -1);
    gui_image_set_source_pal(ui_id_offset_pal(&picture_list_gui, 11), p->handle);
    p->flags &= ~2;
}
