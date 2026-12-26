#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void mp_screen_set_hint(void *, u32);
extern void func_L00_00623DB8(s32, u32, s32, s32);
s32 mp_screen_frame_count = 0;
s32 mp_popup_frame_count = 0;

// Steps the counter for the byte at 0xA9 down, then if the word at 0x250 is below 4 calls the two helpers, and clears 0x250.
void mp_screen_close_frame(void *arg0) {
    s32 var_s1;

    if (*(u8 *)((u8 *)arg0 + 0xA9) == 1) {
        var_s1 = 4;
        mp_popup_frame_count = mp_popup_frame_count - 1;
    } else {
        var_s1 = 0;
        mp_screen_frame_count = mp_screen_frame_count - 1;
    }
    if (*(u32 *)((u8 *)arg0 + 0x250) < 4) {
        mp_screen_set_hint(arg0, 0xFFFFFFFF);
        func_L00_00623DB8(var_s1, *(u32 *)((u8 *)arg0 + 0x250), *(s32 *)((u8 *)arg0 + 0x240), 0);
    }
    *(s32 *)((u8 *)arg0 + 0x250) = -1;
}
