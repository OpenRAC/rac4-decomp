#include "common.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef union { u8 bytes[4]; s32 word; } PackedBytes;

extern void moby_scroll_glow_queue(u8 *);
extern u8 D_L05_003A6CF0[];
u8 *scroll_glow_alt_l05_strip_widths = D_L05_003A6CF0;
u32 scroll_glow_alt_l05_near_color = 0x7F804020;
PackedBytes D_L05_00221FE0 = { { 0x20, 0x40, 0x80, 0x00 } };
f32 D_L05_00221FE8[2] = { 0.5f, 0.5f };
f32 scroll_glow_alt_l05_strip_heights[2] = { 5.0f, 5.0f };
f32 scroll_glow_alt_l05_particle_sizes[2] = { 3.0f, 3.0f };

// On first call, mark the object initialised and fill its state block, then run the common update.
void scroll_glow_moby_update_alt_l05(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (arg0[0x20] == 0) {
        arg0[0x20] = 1;
        *(s32 **)(p + 0x14) = (s32 *)D_L05_00221FE8;
        *(s32 **)(p + 0x10) = (s32 *)scroll_glow_alt_l05_strip_heights;
        *(s32 *)(p + 0xC) = 2;
        *(s32 *)(p + 0x4) = (s32)scroll_glow_alt_l05_strip_widths;
        *(s32 *)(p + 0x18) = scroll_glow_alt_l05_near_color;
        *(s32 *)(p + 0x1C) = D_L05_00221FE0.word;
        *(s32 **)(p + 0x8) = (s32 *)scroll_glow_alt_l05_particle_sizes;
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x20) = scroll_glow_alt_l05_near_color;
    }
    moby_scroll_glow_queue(arg0);
}
