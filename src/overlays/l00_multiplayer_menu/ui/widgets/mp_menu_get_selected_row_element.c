#include "common.h"
#include "names/levels.h"

// Return entry (+0x524 - +0x52C) of the word table at +0x60.

typedef struct MpMenu {
    char _p0[0x60];
    s32 row_elements[1];
    char _p64[0x524 - 0x64];
    s32 selected_index;
    char _p528[0x52C - 0x528];
    s32 first_visible;
} MpMenu;

/* Returns the row element that shows the selected item (selection minus first visible). */
s32 mp_menu_get_selected_row_element(MpMenu *menu) {
    return menu->row_elements[menu->selected_index - menu->first_visible];
}
