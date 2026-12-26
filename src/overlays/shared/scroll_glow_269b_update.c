#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern s32 moby_scroll_glow_queue();
s32 scroll_glow_269b_glow_points = 0;
s32 scroll_glow_269b_near_color = 0;
s32 scroll_glow_269b_far_color = 0;
s32 scroll_glow_269b_strip_widths[2] = { 0, 0 };
s32 scroll_glow_269b_strip_heights[2] = { 0, 0 };
s32 scroll_glow_269b_particle_sizes[2] = { 0, 0 };

// On first call, mark the object initialised and fill its state block, then run the common update.
void scroll_glow_269b_update(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (arg0[0x20] == 0) {
        arg0[0x20] = 1;
        *(s32 **)(p + 0x14) = scroll_glow_269b_strip_widths;
        *(s32 **)(p + 0x10) = scroll_glow_269b_strip_heights;
        *(s32 *)(p + 0xC) = 2;
        *(s32 *)(p + 0x4) = scroll_glow_269b_glow_points;
        *(s32 *)(p + 0x18) = scroll_glow_269b_near_color;
        *(s32 *)(p + 0x1C) = scroll_glow_269b_far_color;
        *(s32 **)(p + 0x8) = scroll_glow_269b_particle_sizes;
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x20) = scroll_glow_269b_near_color;
    }
    moby_scroll_glow_queue(arg0);
}
