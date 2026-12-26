#include "common.h"
#include "names/pal/levels.h"

extern u8 *func_0053E038(s32);
extern void hero_count_nearby(s32);

// Counts the 4 slots whose byte at legs + 0x2B0 or signed byte at legs + 0x2C4 is non-zero; when
// all are, sets legs's byte at +0x43 to 0x11 and calls `hero_count_nearby` on the +0x2B8 word of
// func_0053E038's result.
void walker_check_all_feet_down(u8 *moby, u8 *legs) {
    s32 count = 0;
    u8 *contact = legs + 0x2C4;
    s32 i = 3;

    do {
        if (contact[-0x14] != 0 || *(s8 *)contact != 0) {
            count++;
        }
        i--;
        contact++;
    } while (i >= 0);
    if (count >= 4) {
        u8 *vehicle;
        legs[0x43] = 0x11;
        vehicle = func_0053E038(*(s32 *)(moby + 0xB8));
        if (vehicle != NULL) {
            s32 driver = *(s32 *)(vehicle + 0x2B8);
            if (driver != 0) {
                hero_count_nearby(driver);
            }
        }
    }
}
