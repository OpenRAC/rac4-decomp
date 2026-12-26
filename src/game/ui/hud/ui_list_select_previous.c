#include "common.h"
#include "names/game.h"

extern s32 index_step_previous(s32 *arg0, s32 arg1, s32 arg2);
extern void ui_list_set_selected(void *arg0, s32 arg1);

// Passes &saved (the word at 0x54) to `index_step_previous` with the words at 0x50 and 0x44; if it returns nonzero, calls `ui_list_set_selected`(arg0, saved).
void ui_list_select_previous(void *arg0) {
    s32 sp0 = *(s32 *)((u8 *)arg0 + 0x54);
    if (index_step_previous(&sp0, *(s32 *)((u8 *)arg0 + 0x50), *(s32 *)((u8 *)arg0 + 0x44)) != 0) {
        ui_list_set_selected(arg0, sp0);
    }
}
