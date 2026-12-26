#include "common.h"
#include "names/levels.h"

/* Restores or clears the collision pointer of a moby, of the walker under it and of the walker's
   four legs. */
void turret_set_collision(u8 *moby, s64 enabled)
{
    s32 i;
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (enabled) {
        u8 *walker;
        u8 **legs;
        *(u32 *)(moby + 0x98) = *(u32 *)(*(u8 **)(moby + 0x24) + 0x10);
        walker = *(u8 **)(vars + 0x228);
        if (walker) {
            *(u32 *)(walker + 0x98) = *(u32 *)(*(u8 **)(walker + 0x24) + 0x10);
            legs = (u8 **)(*(u8 **)(*(u8 **)(vars + 0x228) + 0xAC) + 0xD0);
            for (i = 3; i >= 0; i--, legs++) {
                u8 *leg = *legs;
                if (leg)
                    *(u32 *)(leg + 0x98) = *(u32 *)(*(u8 **)(leg + 0x24) + 0x10);
            }
        }
    } else {
        u8 *walker;
        u8 **legs;
        *(u32 *)(moby + 0x98) = 0;
        walker = *(u8 **)(vars + 0x228);
        if (walker) {
            *(u32 *)(walker + 0x98) = 0;
            legs = (u8 **)(*(u8 **)(*(u8 **)(vars + 0x228) + 0xAC) + 0xD0);
            for (i = 3; i >= 0; i--, legs++) {
                u8 *leg = *legs;
                if (leg)
                    *(u32 *)(leg + 0x98) = 0;
            }
        }
    }
}
