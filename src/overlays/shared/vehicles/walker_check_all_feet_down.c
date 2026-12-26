#include "common.h"
#include "names/levels.h"

extern u8 *func_006ACB90(s32);
extern void hero_count_nearby(s32);

/* Counts the legs with a planted or contact flag; when all four have one, sets the byte at +0x43
   to 0x14 and calls `hero_count_nearby` on the vehicle driver. */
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
        legs[0x43] = 0x14;
        vehicle = func_006ACB90(*(s32 *)(moby + 0xB8));
        if (vehicle != NULL) {
            s32 driver = *(s32 *)(vehicle + 0x2B8);
            if (driver != 0) {
                hero_count_nearby(driver);
            }
        }
    }
}
