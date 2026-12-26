#include "common.h"
#include "names/game.h"

s32 gui_page_handle_get(s32);                             /* extern */
void func_L00_00697558(s32, s32);                      /* extern */

/* For each index 0 to 4, passes the object returned by `gui_page_handle_get` and the argument to
   func_L00_00697558. */
void func_L00_0061DE00(s32 value) {
    s32 entry;
    s32 i;

    i = 0;
    do {
        entry = gui_page_handle_get(i);
        i += 1;
        func_L00_00697558(entry, value);
    } while (i < 5);
}
