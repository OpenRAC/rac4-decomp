#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_menu_states_short[];
extern u8 ui_menu_page_handlers[];

/* Dispatch based on array lookup and function pointer */
void ui_menu_run_page_enter_handler(s32 arg0) {
    void *ptr;
    void *ptr2;
    void (*func_ptr)(s32);
    s32 offset;
    u8 *table_entry;

    offset = arg0 * 0x3C;
    table_entry = ui_menu_states_short + offset;
    if (table_entry[0] != 0) {
        offset = *(s32 *)(table_entry + 0x4) * 0x10;
        ptr2 = ui_menu_page_handlers + offset;
        func_ptr = *(void (**)(s32))(ptr2 + 0x8);
        if (func_ptr != NULL) {
            func_ptr(arg0);
        }
    }
}
