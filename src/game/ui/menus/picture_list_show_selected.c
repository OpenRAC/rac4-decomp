#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct PictureListEntry {
    char _p0[0x8];
    s32 f8;
    s32 picture_index;
} PictureListEntry;

typedef struct UiListRow {
    char _p0[0x8];
    PictureListEntry *f8;
    char _pC[0xC];
} UiListRow;

typedef struct UiList {
    char _p0[0x34];
    UiListRow *rows;
    char _p38[0x1C];
    s32 selected_row;
} UiList;

typedef struct PictureListMenu {
    char _p0[0x8];
    s32 f8;
    char _pC[0x4];
    s32 picture_image;
    char _p14[0xDC];
    UiList list;
    char _p148[0x14];
} PictureListMenu;

typedef struct ImageAsset {
    s32 f0;
    s32 f4;
} ImageAsset;

extern s32 text_get(s32);
extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void asset_cache_release_handle(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 gui_image_set_source(u32 id, u32 value);

extern ImageAsset picture_list_entry_image_assets[];
extern s32 picture_list_gui;
extern PictureListMenu picture_list_screens[];

static inline UiListRow *func_004D1C00_get(UiList *s)
{
    if (s->selected_row < 0) {
        return 0;
    }
    return &s->rows[s->selected_row];
}

/* Shows the text and picture of the selected entry and clears dirty bit 2. */
void picture_list_show_selected(void)
{
    PictureListMenu *e = &picture_list_screens[gui_context_current()];
    PictureListEntry *t = func_004D1C00_get(&e->list)->f8;
    s32 label = ui_id_offset(&picture_list_gui, 0x10);
    ImageAsset *d;

    gui_element_set_text(label, (const char *)text_get(t->f8));
    d = &picture_list_entry_image_assets[t->picture_index];
    if (e->picture_image != 0) {
        asset_cache_release_handle(e->picture_image);
        e->picture_image = 0;
    }
    e->picture_image = asset_cache_request(d, -1);
    gui_image_set_source(ui_id_offset(&picture_list_gui, 0xB), e->picture_image);
    e->f8 &= ~2;
}
