#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 item_select_get_setting_page(s32);
extern s32 item_select_get_level_page(void);
extern u8 squad_item_is_owned(s32);
extern u8 item_select_screens[];
extern s32 item_select_slot_pages[];

s32 item_select_pages_initialized = 0;

/* Returns the page shown for entry arg0 of the current player, filling the table on first use; its last entry is page 15. */
s32 item_select_get_page(s32 arg0)
{
    u8 *player = item_select_screens + gui_context_current() * 0x64;
    s32 value;
    s32 last = 0xF;

    if (arg0 == 8) {
        return item_select_get_setting_page(*(s32 *)(player + 0x38));
    }
    if (arg0 == 9) {
        return item_select_get_level_page();
    }
    value = 0xB;
    if (squad_item_is_owned(5) != 0) {
        value = 0xC;
    }
    if (item_select_pages_initialized == 0) {
        s32 *table = item_select_slot_pages;

        table[1] = 0x11;
        table[2] = 0xE;
        table[3] = value;
        table[5] = 3;
        table[6] = 4;
        table[7] = 2;
        table[8] = 9;
        table[9] = 0x12;
        table[10] = 0xD;
        table[4] = 1;
        table[11] = last;
        table[0] = 0x10;
        item_select_pages_initialized = 1;
    }
    return item_select_slot_pages[arg0];
}
