#include "common.h"
#include "names/levels.h"

/* Gives the vehicle, its attached moby and that moby's four parts their class's value at +0x10
   in the field at +0x98, or zeroes it when disabled. Probably toggles their collision. */
void ridden_vehicle_set_collision(u8 *moby, s64 enabled)
{
    s32 i;
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (enabled) {
        u8 *attached;
        u8 **slots;
        *(u32 *)(moby + 0x98) = *(u32 *)(*(u8 **)(moby + 0x24) + 0x10);
        attached = *(u8 **)(vars + 0x2F4);
        if (attached) {
            *(u32 *)(attached + 0x98) = *(u32 *)(*(u8 **)(attached + 0x24) + 0x10);
            slots = (u8 **)(*(u8 **)(*(u8 **)(vars + 0x2F4) + 0xAC) + 0xD0);
            for (i = 3; i >= 0; i--, slots++) {
                u8 *part = *slots;
                if (part)
                    *(u32 *)(part + 0x98) = *(u32 *)(*(u8 **)(part + 0x24) + 0x10);
            }
        }
    } else {
        u8 *attached;
        u8 **slots;
        *(u32 *)(moby + 0x98) = 0;
        attached = *(u8 **)(vars + 0x2F4);
        if (attached) {
            *(u32 *)(attached + 0x98) = 0;
            slots = (u8 **)(*(u8 **)(*(u8 **)(vars + 0x2F4) + 0xAC) + 0xD0);
            for (i = 3; i >= 0; i--, slots++) {
                u8 *part = *slots;
                if (part)
                    *(u32 *)(part + 0x98) = 0;
            }
        }
    }
}
