#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

extern s32 moby_scroll_glow_queue();
extern u8 D_0039D730[];
extern u8 D_0039D748[];
extern u8 D_0039D760[];
s32 scroll_glow_26b3_glow_points = 0;
s32 scroll_glow_26b3_near_color = 0;
s32 scroll_glow_26b3_far_color = 0;

// On first call, mark the object initialised and fill its state block, then run the common update.
void scroll_glow_26b3_update(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (arg0[0x20] == 0) {
        arg0[0x20] = 1;
        *(u8 **)(p + 0x14) = D_0039D730;
        *(u8 **)(p + 0x10) = D_0039D748;
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 0x4) = scroll_glow_26b3_glow_points;
        *(s32 *)(p + 0x18) = scroll_glow_26b3_near_color;
        *(s32 *)(p + 0x1C) = scroll_glow_26b3_far_color;
        *(u8 **)(p + 0x8) = D_0039D760;
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x20) = scroll_glow_26b3_near_color;
    }
    moby_scroll_glow_queue(arg0);
}
