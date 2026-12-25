#include "common.h"
#include "names/game.h"

extern s32 func_00497628(s32 *, s32, s32);
extern void ui_list_set_selected(void *, s32);

/* Calls func_00497628 with three fields of arg0; if it returns nonzero, calls `ui_list_set_selected` with field 0x54. */
void func_004A1310(void *arg0) {
    s32 sp0;

    sp0 = *(s32 *)((u8 *)arg0 + 0x54);
    if (func_00497628(&sp0, *(s32 *)((u8 *)arg0 + 0x50), *(s32 *)((u8 *)arg0 + 0x44)) != 0) {
        ui_list_set_selected(arg0, sp0);
    }
}
