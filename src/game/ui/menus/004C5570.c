/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00505D30(s32);

/* Calls func_00505D30 with slot 0xF, the slot the menu's screen was registered in. */
void func_004C5570(void) {
    func_00505D30(0xF);
}
