#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_page_set_next_screen(void *arg0, s32 arg1);
extern void *gui_manager_init();
extern s32 gui_manager_short_view[];

/* Passes the value to `gui_page_set_next_screen` on the current page, which stores it in a free slot of the
   page. Returns its result, or 0 without a page. */
s32 gui_set_next_screen(s32 value) {
    u8 *manager;
    u8 *data;
    s32 page;
    s32 result;

    result = 0;
    if (gui_manager_short_view[1] != 0) {
        manager = (u8 *)gui_manager_short_view;
    } else {
        manager = gui_manager_init();
    }
    data = *(u8 **)(manager + 4);
    page = 0;
    if (data != NULL) {
        page = *(s32 *)(data + (*(s32 *)(data + 0x14) << 2));
    }
    if (page != 0) {
        result = gui_page_set_next_screen((void *)page, value);
    }
    return result;
}
