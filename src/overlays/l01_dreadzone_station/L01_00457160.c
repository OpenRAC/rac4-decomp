#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L01_00513E78();
extern s32 moby_pool_release(void *object);
s32 scroll_glow_copy_glow_points = 0;
s32 scroll_glow_copy_near_color = 0;
s32 scroll_glow_copy_far_color = 0;
s32 scroll_glow_copy_strip_widths[2] = {0, 0};
s32 scroll_glow_copy_strip_heights[2] = {0, 0};
s32 scroll_glow_copy_particle_sizes[2] = {0, 0};

/* One-time init of an object's extra block, then calls the update function (twin of L01_00457000). */
void func_L01_00457160(u8 *o) {
    s32 *p = *(s32 **)(o + 0xAC);
    if (o[0x20] == 0) {
        o[0x20] = 1;
        p[5] = (s32)scroll_glow_copy_strip_widths;
        p[4] = (s32)scroll_glow_copy_strip_heights;
        p[3] = 2;
        p[1] = scroll_glow_copy_glow_points;
        p[6] = scroll_glow_copy_near_color;
        p[7] = scroll_glow_copy_far_color;
        p[2] = (s32)scroll_glow_copy_particle_sizes;
        p[0] = 0;
        p[8] = scroll_glow_copy_near_color;
        moby_pool_release(o);
    }
    func_L01_00513E78(o);
}
