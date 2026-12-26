/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005B0ED8(s32, s32, s32, s32);

/* Calls func_L00_005B0ED8 with three zeros and 0x30. */
void split_screen_fill_alpha_callback(void) {
    func_L00_005B0ED8(0, 0, 0, 0x30);
}
