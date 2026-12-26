/* cflags:  */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s64 index_step_next(s32 *, s32, s64);
extern s64 ui_list_set_selected(void *, s64);

/* Calls `index_step_next` with three fields of arg0; if it returns nonzero, calls `ui_list_set_selected` with field 0x54. */
void ui_list_select_next_level(void *arg0) {
    s32 sp0;

    sp0 = *(s32 *)((u8 *)arg0 + 0x54);
    if (index_step_next(&sp0, *(s32 *)((u8 *)arg0 + 0x50), *(s32 *)((u8 *)arg0 + 0x44)) != 0) {
        ui_list_set_selected(arg0, sp0);
    }
}
