#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_popup_frame_count = 0;
s32 mp_screen_frame_count = 0;
extern void func_L00_00623B08(s32, s32);
extern void func_L00_00623C30(s32, s32, s32);
extern void func_L00_00623D08(s32, s32, s32, s32, s32);
extern void mp_screen_set_hint(void *, u32);

/* Opens the screen's frame: takes a slot from the modal or normal counter and, below 4 slots,
   sets its title element `title` and help text `hint`. */
void mp_screen_open_frame(void *screen, u32 title, s32 hint) {
    s32 layer;
    s32 var_v0;
    s32 mask;

    if (*(u8 *)((u8 *)screen + 0xA9) == 1) {
        layer = 4;
        var_v0 = mp_popup_frame_count + 1;
        mp_popup_frame_count = var_v0;
        *(s32 *)((u8 *)screen + 0x250) = var_v0;
    } else {
        layer = 0;
        var_v0 = mp_screen_frame_count + 1;
        mp_screen_frame_count = var_v0;
        *(s32 *)((u8 *)screen + 0x250) = var_v0;
    }
    if (*(u32 *)((u8 *)screen + 0x250) < 4U) {
        mask = *(s32 *)((u8 *)screen + 0x240);
        func_L00_00623D08(layer, *(s32 *)((u8 *)screen + 0x250), mask | ((title / 41) * 0x29), mask | title, 0);
        func_L00_00623C30(layer, *(s32 *)((u8 *)screen + 0x250), 1);
        func_L00_00623B08(layer, *(s32 *)((u8 *)screen + 0x250));
        mp_screen_set_hint(screen, hint);
        *(u32 *)((u8 *)screen + 0x258) = title;
    }
}
