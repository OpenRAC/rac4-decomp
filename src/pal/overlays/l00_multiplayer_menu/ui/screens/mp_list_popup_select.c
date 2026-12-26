#include "pal/multiplayer_menu_items.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuItemMethods base;
    void (*set)(PalMenuItem *, s32, s32);
} RowMethods;

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x260 - 0x244];
    char *items[256];
    s32 count;
    s32 top;
    s32 selected;
} ListMenu;

extern void mp_widget_set_fitted_text_primary_pal(char *, s32, s32, PalMenuItem *, f32);

static inline void selectRow(PalMultiplayerMenu *menu, s32 selected, s32 top)
{
    mp_screen_set_selection(menu, 1 + (selected - top), 0);
}

/* Refresh six visible rows. Item zero is outside the scrolling list. */
void mp_list_popup_select(ListMenu *menu, s32 index)
{
    s32 i, n;
    s32 limit = menu->count - 1;

    n = index <= limit ? index : limit;
    if (n < 0)
        n = 0;
    menu->top = menu->selected = n;
    if (menu->top + 5 >= menu->count) {
        s32 top = menu->count - 6;
        if (top > limit)
            top = limit;
        if (top < 0)
            top = 0;
        menu->top = top;
    }

    for (i = 0; i < 6; i++) {
        s32 idx = i + menu->top;
        PalMenuItem *row;

        if (idx < menu->count) {
            mp_widget_set_fitted_text_primary_pal(menu->items[idx], 0, menu->base.f240 | 0x14, menu->base.fB0[i + 1], 1.0f);
            row = menu->base.fB0[i + 1];
            ((RowMethods *)row->f58)->set(row, 4, 0);
        } else {
            row = menu->base.fB0[i + 1];
            ((RowMethods *)row->f58)->set(row, 1, 0);
        }
    }
    selectRow(&menu->base, menu->selected, menu->top);
}
