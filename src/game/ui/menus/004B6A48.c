/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00497980(s32);
s32 func_004983E8(s32);
s32 func_00498CF8();
s32 func_0049B0D8(s32);
s32 func_0049F478(s32);

/* When menu button query 6 returns 0xD, leaves through func_00498CF8 with UI sound 5; in all
   cases closes the player's list and calls func_0049B0D8. */
void func_004B6A48(s32 player) {
    if (func_004983E8(6) == 0xD) {
        func_00498CF8();
        func_00497980(5);
    }
    func_0049F478(player);
    func_0049B0D8(player);
}
