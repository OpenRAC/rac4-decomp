/* cflags: */
/* Same code as `scroll_glow_269b_update` (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern void moby_scroll_glow_queue(u8 *arg0);
extern u8 D_L05_003A6CF0[];
s32 scroll_glow_alt_l05_glow_points = (s32)D_L05_003A6CF0;
s32 scroll_glow_alt_l05_near_color = 0x7F804020;
s32 scroll_glow_alt_l05_far_color = 0x00804020;
s32 scroll_glow_alt_l05_strip_widths[2] = {0x3F000000, 0x3F000000};
s32 scroll_glow_alt_l05_strip_heights[2] = {0x40A00000, 0x40A00000};
s32 scroll_glow_alt_l05_particle_sizes[2] = {0x40400000, 0x40400000};

/* First call: marks the object started and fills its state block from the globals, then runs `moby_scroll_glow_queue`. */
void scroll_glow_moby_update_alt_l05(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0xAC);

    if (*(u8 *)(arg0 + 0x20) == 0) {
        *(u8 *)(arg0 + 0x20) = 1;
        *(s32 *)(s + 0x14) = (s32)scroll_glow_alt_l05_strip_widths;
        *(s32 *)(s + 0x10) = (s32)scroll_glow_alt_l05_strip_heights;
        *(s32 *)(s + 0xC) = 2;
        *(s32 *)(s + 4) = scroll_glow_alt_l05_glow_points;
        *(s32 *)(s + 0x18) = scroll_glow_alt_l05_near_color;
        *(s32 *)(s + 0x1C) = scroll_glow_alt_l05_far_color;
        *(s32 *)(s + 8) = (s32)scroll_glow_alt_l05_particle_sizes;
        *(s32 *)s = 0;
        *(s32 *)(s + 0x20) = scroll_glow_alt_l05_near_color;
    }
    moby_scroll_glow_queue(arg0);
}
