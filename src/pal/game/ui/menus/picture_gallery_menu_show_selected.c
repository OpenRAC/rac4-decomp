#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    s32 f0, f4;
    void *data;
    char tail[12];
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
    s32 handle;
    char pad[0x330];
    List list;
    char tail[0x14];
} PictureGalleryMenuPage;
extern PictureGalleryMenuPage picture_gallery_menus[];
extern s32 picture_gallery_menu_gui;
extern char picture_gallery_picture_assets[];
extern s32 gui_context_current_pal(void), asset_cache_request_pal(void *, s32), ui_id_offset_pal(s32 *, s32), gui_image_set_source_pal(s32, u32);
extern void asset_cache_release_handle(s32);
static inline UiListRow *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Loads the picture of the selected entry into the picture widget, releasing the previous one,
   and clears dirty bit 2. */
void picture_gallery_menu_show_selected(void)
{
    PictureGalleryMenuPage *page = picture_gallery_menus + gui_context_current_pal();
    List *list = &page->list;
    if (list->count > 0) {
        UiListRow *item;
        if (page->handle) {
            asset_cache_release_handle(page->handle);
            page->handle = 0;
        }
        item = selected(list);
        page->handle = asset_cache_request_pal(picture_gallery_picture_assets + (*(s32 *)item->data) * 8, -1);
        gui_image_set_source_pal(ui_id_offset_pal(&picture_gallery_menu_gui, 4), page->handle);
    }
    page->flags &= ~2;
}
