/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

extern s32 func_005D6FC8(void);
extern s32 func_L00_005F5068(s32, s32, s32, u32, u32);
extern s32 frontend_return_screen;
s32 mp_profile_card_next_step = 0;

// Runs the menu step: if the probe returns 0xB, start the sequence and call the object's vtable slot; otherwise check for 0x12 and set the flag.
s32 func_L00_00755AD8(void *arg0) {
    s32 probe;

    if (func_005D6FC8() == 0xB) {
        func_L00_005F5068(0x10, 1, 4, 0, 0);
        frontend_return_screen = 6;
        (*(void (**)(void *))(*(u8 **)((u8 *)arg0 + 0x58) + 0x140))(arg0);
        return 1;
    }
    probe = func_005D6FC8();
    if (probe != 0x12) {
        return 0;
    }
    mp_profile_card_next_step = 1;
    return 1;
}
