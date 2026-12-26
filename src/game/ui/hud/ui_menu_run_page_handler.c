#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_menu_states_short[];
extern u8 ui_menu_page_handlers[];

typedef struct {
    u8 pad0[0xC];
    void (*func)(s32);
} UiMenuPage;

/* If the player's menu is open, calls the handler at 0xC of its current page. */
void ui_menu_run_page_handler(s32 player) {
    s32 offset;
    u8 *menu;
    s32 page;
    UiMenuPage *entry;
    void (*func_ptr)(s32);

    offset = player * 0x3C;
    menu = ui_menu_states_short + offset;

    if (*menu != 0) {
        page = *(s32 *)(menu + 4);
        entry = (UiMenuPage *)(ui_menu_page_handlers + (page << 4));
        func_ptr = entry->func;
        if (func_ptr != NULL) {
            func_ptr(player);
        }
    }
}
