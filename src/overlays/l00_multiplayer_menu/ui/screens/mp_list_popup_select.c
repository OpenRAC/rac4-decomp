#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "names/levels.h"

typedef struct {
    PalMenuItemMethods base;
    void (*f24)(PalMenuItem *, s32, s32);
} WidgetMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x260 - 0x244];
    s32 entries[256];
    s32 count;
    s32 first;
    s32 selected;
} MpListPopup;

extern void mp_widget_set_fitted_text_primary(s32, s32, s32, PalMenuItem *, f32);

/* Selects an entry of the list popup, clamped to the list, scrolls so that it is visible and
   refreshes the six rows. */
void mp_list_popup_select(MpListPopup *list, s32 index) {
    s32 last = list->count - 1;
    s32 i;
    s32 row = index > last ? last : index;
    row = row < 0 ? 0 : row;
    list->selected = row;
    list->first = row;
    if (row + 5 >= list->count) {
        s32 first = list->count - 6;
        first = first > last ? last : first;
        list->first = first < 0 ? 0 : first;
    }

    for (i = 0; i < 6; i++) {
        if (i + list->first < list->count) {
            mp_widget_set_fitted_text_primary(list->entries[i + list->first], 0, list->menu.f240 | 0x14, list->menu.fB0[i + 1], 1.0f);
            ((WidgetMethods *)list->menu.fB0[i + 1]->f58)->f24(list->menu.fB0[i + 1], 4, 0);
        } else {
            ((WidgetMethods *)list->menu.fB0[i + 1]->f58)->f24(list->menu.fB0[i + 1], 1, 0);
        }
    }
    mp_screen_set_selection(&list->menu, list->selected - list->first + 1, 0);
}
