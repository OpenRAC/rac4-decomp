#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef union { u8 bytes[4]; s32 word; } PackedBytes;

typedef struct {
    char pad0[0x20];
    u8 f20;
    char pad21[0x8B];
    s32 *fAC;
} Type1;

extern u8 D_L01_003A6AE0[];
u8 *scroll_glow_copy_glow_points = D_L01_003A6AE0;
u32 scroll_glow_copy_near_color = 0x7F804020;
PackedBytes scroll_glow_copy_far_color = { { 0x20, 0x40, 0x80, 0x00 } };
f32 scroll_glow_copy_strip_widths[2] = { 0.5f, 0.5f };
f32 scroll_glow_copy_strip_heights[2] = { 3.0f, 3.0f };
f32 scroll_glow_copy_particle_sizes[2] = { 1.5f, 1.5f };

extern s32 moby_pool_release(Type1 *);
extern void moby_scroll_glow_queue(Type1 *);

/* First call: fills the nine words at fAC from small globals, then runs the common update. */
void scroll_glow_212e_update(Type1 *a0) {
    s32 *p = a0->fAC;

    if (a0->f20 == 0) {
        a0->f20 = 1;
        p[5] = (s32)scroll_glow_copy_strip_widths;
        p[4] = (s32)scroll_glow_copy_strip_heights;
        p[3] = 2;
        p[1] = (s32)scroll_glow_copy_glow_points;
        p[6] = scroll_glow_copy_near_color;
        p[7] = scroll_glow_copy_far_color.word;
        p[2] = (s32)scroll_glow_copy_particle_sizes;
        p[0] = 0;
        p[8] = scroll_glow_copy_near_color;
        moby_pool_release(a0);
    }
    moby_scroll_glow_queue(a0);
}
