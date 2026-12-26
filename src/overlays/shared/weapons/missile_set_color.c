#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
extern u32 missile_colors[];
extern u32 color_mix(u32, u32, f32);
/* Sets a moby's color set from a table entry: five blended tints with different alphas in its
   private data, two of them copied into two sub-records. */
void missile_set_color(u8 *moby, u8 color_index) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *q;
    s32 i;
    vars[0x4F] = color_index;
    *(u32 *)(vars + 0x60) = color_mix(missile_colors[vars[0x4F]], 0x808080, 0.5f) | 0xA0000000;
    *(u32 *)(vars + 0x64) = color_mix(missile_colors[vars[0x4F]], 0x808080, 0.3f) | 0x20000000;
    *(u32 *)(vars + 0x68) = color_mix(missile_colors[vars[0x4F]], 0x808080, 0.3f) | 0x80000000;
    *(u32 *)(vars + 0x6C) = color_mix(missile_colors[vars[0x4F]], 0x808080, 0.0f) | 0x20000000;
    *(u32 *)(vars + 0x1C) = color_mix(missile_colors[vars[0x4F]], 0x808080, 0.75f);
    q = vars;
    for (i = 1; i >= 0; i--) {
        *(u32 *)(q + 0xD0) = *(u32 *)(vars + 0x60);
        *(u32 *)(q + 0xD4) = *(u32 *)(vars + 0x68);
        q += 0x40;
    }
}
