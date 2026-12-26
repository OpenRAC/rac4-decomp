#include "common.h"
#include "names/levels.h"

// Return entry +0x524 of the word table at +0x124.

typedef struct MpMenu {
    char _p0[0x124];
    s32 items[1];
    char _p128[0x524 - 0x128];
    s32 selected_index;
} MpMenu;

/* Returns the selected child widget. */
s32 mp_menu_get_selected_item(MpMenu *menu) {
    return menu->items[menu->selected_index];
}
