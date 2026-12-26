#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct MenuScreenHandlers { void (*fn)(void); s32 exit; s32 f8; s32 fC; } MenuScreenHandlers;
extern u8 D_0021EE18;
extern MenuScreenHandlers ui_menu_page_handlers[];
extern u8 ui_menu_states_short[];
extern u8 ui_menu_open_count_short[8];
extern void fill_words(void *p, s32 v, s32 n);

// Clear two tables, set per-entry values in `ui_menu_states_short` by D_0021EE18, then call every registered init function.
void ui_menus_init(void)
{
    u8 *p;
    s32 k;
    s32 i;
    void (*fn)(void);

    fill_words(ui_menu_states_short, 0, 0xF0);
    fill_words(ui_menu_open_count_short, 0, 8);
    k = 3;
    p = ui_menu_states_short + 8;
    do {
        k -= 1;
        if (D_0021EE18 != 0) {
            *(s32 *)(p - 4) = 0x20;
            *(s32 *)p = 0x20;
        } else {
            *(s32 *)(p - 4) = 1;
            *(s32 *)p = 1;
        }
        p += 0x3C;
    } while (k >= 0);
    i = 0;
    while (i < 37) {
        fn = ui_menu_page_handlers[i++].fn;
        if (fn != 0) {
            fn();
        }
    }
}
