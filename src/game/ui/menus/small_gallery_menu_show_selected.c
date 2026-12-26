#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct {
    s32 f0, f4;
    void *data;
    char tail[0xC];
} UiListRow;
typedef struct {
    char pad[0x34];
    UiListRow *items;
    char tail[0x18];
    s32 count, index;
} List;
typedef struct {
    s32 f0, f4;
    s32 flags;
    char pad[0xA8];
    List list;
    char pad2[0x14];
    s32 handle;
} SmallGalleryMenuPage;
extern SmallGalleryMenuPage small_gallery_menus[];
extern s32 small_gallery_menu_gui;
extern char small_gallery_picture_assets[];
extern s32 gui_context_current(void), asset_cache_request(void *, s32), ui_id_offset(s32 *, s32), gui_image_set_source(s32, u32);
extern void asset_cache_release_handle(s32);
static inline UiListRow *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Loads the picture of the selected entry into the picture widget, releasing the previous one,
   and clears dirty bit 2. */
void small_gallery_menu_show_selected(void)
{
    SmallGalleryMenuPage *page = small_gallery_menus + gui_context_current();
    List *list = &page->list;
    if (list->count > 0) {
        UiListRow *item;
        if (page->handle) {
            asset_cache_release_handle(page->handle);
            page->handle = 0;
        }
        item = selected(list);
        page->handle = asset_cache_request(small_gallery_picture_assets + (*(s32 *)item->data) * 8, -1);
        gui_image_set_source(ui_id_offset(&small_gallery_menu_gui, 4), page->handle);
    }
    page->flags &= ~2;
}
