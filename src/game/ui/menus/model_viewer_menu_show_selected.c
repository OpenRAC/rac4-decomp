#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct Moby {
    u8 pad[0x23];
    u8 alpha;
} Moby;
typedef struct ModelViewerEntry {
    u8 pad[8];
    Moby *obj;
    s32 picture_index;
    s32 f10, f14, f18, f1C, f20;
} ModelViewerEntry;
typedef struct Item {
    u8 pad[8];
    ModelViewerEntry *data;
    u8 tail[12];
} Item;
typedef struct List {
    u8 pad[0x34];
    Item *items;
    u8 pad38[0x18];
    s32 count, index;
    u8 tail[0x1C];
} List;
typedef struct ModelViewerMenuPage {
    u32 f0;
    s32 flags;
    u8 pad[0xDC];
    List list;
    s32 picture_handle;
    u8 tail[0xC];
} ModelViewerMenuPage;
typedef struct Slot {
    u8 pad[8];
    Moby *obj;
    u8 tail[0x18];
} Slot;
typedef struct Desc {
    s32 a, b;
} Desc;
extern u8 model_viewer_menus[];
extern s32 model_viewer_menu_gui;
extern Desc model_viewer_picture_assets[];
extern Slot model_viewer_entries[];
extern s32 gui_context_current(void);
extern void gui_moby_animate_and_draw(Moby *);
extern void moby_update_pose(Moby *);
extern void moby_update_bounds(Moby *);
extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void asset_cache_release_handle(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_image_set_source(u32 id, u32 value);
static inline Item *current(List *l)
{
    s32 i = l->index;
    if (i < 0)
        return 0;
    return (Item *)((u32)l->items + (u32)i * 24);
}
/* Shows the texts, picture and model of the selected entry, hiding the other six models, and
   clears dirty bit 2. */
void model_viewer_menu_show_selected(void)
{
    ModelViewerMenuPage *page = (ModelViewerMenuPage *)((u32)model_viewer_menus + (u32)gui_context_current() * 0x168);
    List *list = &page->list;
    ModelViewerEntry *entry;
    s32 i;
    if (list->count > 0) {
        entry = current(list)->data;
        gui_element_set_text(ui_id_offset(&model_viewer_menu_gui, 9), (const char *)entry->f10);
        gui_element_set_text(ui_id_offset(&model_viewer_menu_gui, 0x10), (const char *)entry->f14);
        gui_element_set_text(ui_id_offset(&model_viewer_menu_gui, 0xC), (const char *)entry->f18);
        gui_element_set_text(ui_id_offset(&model_viewer_menu_gui, 0x11), (const char *)entry->f1C);
        gui_element_set_text(ui_id_offset(&model_viewer_menu_gui, 0xA), (const char *)entry->f20);
        if (page->picture_handle != 0) {
            asset_cache_release_handle(page->picture_handle);
            page->picture_handle = 0;
        }
        page->picture_handle = asset_cache_request(&model_viewer_picture_assets[entry->picture_index], -1);
        gui_image_set_source(ui_id_offset(&model_viewer_menu_gui, 4), page->picture_handle);
        for (i = 0; i < 6; i++) {
            Moby *moby = model_viewer_entries[i].obj;
            moby->alpha = 0;
            gui_moby_animate_and_draw(moby);
            moby_update_pose(moby);
            moby_update_bounds(moby);
        }
        entry->obj->alpha = 0x80;
        gui_moby_animate_and_draw(entry->obj);
        moby_update_pose(entry->obj);
        moby_update_bounds(entry->obj);
    }
    page->flags &= ~2;
}
