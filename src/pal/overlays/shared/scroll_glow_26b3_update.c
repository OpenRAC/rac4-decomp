#include "common.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

extern void moby_scroll_glow_queue(void *);
extern u8 D_0039D730[];
extern u8 D_0039D748[];
extern u8 D_0039D760[];

s32 scroll_glow_26b3_glow_points = 0;
s32 scroll_glow_26b3_near_color = 0;
s32 scroll_glow_26b3_far_color = 0;

// On first use fills the object's data block with its tables and parameters, then runs the common update.
void scroll_glow_26b3_update(u8 *o)
{
    u8 *d = *(u8 **)(o + 0xAC);

    if (o[0x20] == 0) {
        o[0x20] = 1;
        *(void **)(d + 0x14) = D_0039D730;
        *(void **)(d + 0x10) = D_0039D748;
        *(s32 *)(d + 0xC) = 0;
        *(s32 *)(d + 0x4) = scroll_glow_26b3_glow_points;
        *(s32 *)(d + 0x18) = scroll_glow_26b3_near_color;
        *(s32 *)(d + 0x1C) = scroll_glow_26b3_far_color;
        *(void **)(d + 0x8) = D_0039D760;
        *(s32 *)(d + 0x0) = 0;
        *(s32 *)(d + 0x20) = scroll_glow_26b3_near_color;
    }
    moby_scroll_glow_queue(o);
}
