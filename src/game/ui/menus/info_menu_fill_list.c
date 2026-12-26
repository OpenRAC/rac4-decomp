#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 pad0[8]; s32 dirty_flags; } InfoMenu;
extern void ui_list_clear_rows(void *);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 gui_context_current(void);
extern void info_menu_fill_entries(void);
extern u8 info_menus_short[];
extern u8 info_menu_entries[];

// Reset the 0x114-byte record of `info_menus_short` selected by `gui_context_current`: run
// `info_menu_fill_entries` and `ui_list_clear_rows` on its +0xA8 block, run `ui_list_insert_row` for six
// output slots at `info_menu_entries` (8 bytes each) with -1, then set bit 1 and clear bit
// 0 of its +8 flags.
void info_menu_fill_list(void) {
    s32 count = 5;
    InfoMenu *record;
    u8 *out;
    record = (InfoMenu *)(info_menus_short + (gui_context_current() * 0x114));
    info_menu_fill_entries();
    ui_list_clear_rows((u8 *)record + 0xA8);
    out = info_menu_entries;
    do {
        ui_list_insert_row((u8 *)record + 0xA8, out, -1);
        out += 8;
        count--;
    } while (count >= 0);
    record->dirty_flags = (record->dirty_flags | 2) & ~1;
}
