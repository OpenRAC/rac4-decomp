#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

s32 message_table_load_language(s32);                             /* extern */
s32 text_get(s32);                             /* extern */
void ui_list_set_items(s32, s32, void *);               /* extern */
extern s32 language_menu_entries[];

/* Applies the given value with `message_table_load_language` and rebuilds the three menu entry labels. */
void language_menu_set_language(s32 value) {
    s32 *entries;
    s32 v0;

    message_table_load_language(value & 0xFFFF);
    v0 = text_get(0x150);
    entries = language_menu_entries;
    entries[1] = v0;
    entries[4] = text_get(0x151);
    entries[7] = text_get(0x153);
    entries[10] = text_get(0x154);
    entries[13] = text_get(0x152);
    ui_list_set_items(0, 5, entries);
}
