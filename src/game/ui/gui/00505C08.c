#include "common.h"
#include "names/game.h"

extern s32 gui_page_set_next_screen(void *arg0, s32 arg1);
extern void *func_005010E0();
extern s32 D_222038_[];

/* Passes the value to `gui_page_set_next_screen` on the current page, which stores it in a free slot of the
   page. Returns its result, or 0 without a page. */
s32 func_00505C08(s32 value) {
    u8 *manager;
    u8 *data;
    s32 page;
    s32 result;

    result = 0;
    if (D_222038_[1] != 0) {
        manager = (u8 *)D_222038_;
    } else {
        manager = func_005010E0();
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
