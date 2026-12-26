#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    char pad0[0x20];
    u8 f20;
    char pad21[0x8B];
    s32 *fAC;
} Type1;

s32 D_002217F0 = 0;
s32 D_002217F4 = 0;
s32 D_002217F8 = 0;
s32 D_00221800[2] = { 0 };
s32 scroll_glow_212d_strip_heights[2] = { 0 };
s32 scroll_glow_212d_particle_sizes[2] = { 0 };

extern void moby_pool_release_pal(Type1 *);
extern void moby_scroll_glow_queue(Type1 *);

/* First call: fills the nine words at fAC from small globals, then runs the common update. */
void scroll_glow_212d_update(Type1 *a0) {
    s32 *p = a0->fAC;

    if (a0->f20 == 0) {
        a0->f20 = 1;
        p[5] = (s32)D_00221800;
        p[4] = (s32)scroll_glow_212d_strip_heights;
        p[3] = 2;
        p[1] = D_002217F0;
        p[6] = D_002217F4;
        p[7] = D_002217F8;
        p[2] = (s32)scroll_glow_212d_particle_sizes;
        p[0] = 0;
        p[8] = D_002217F4;
        moby_pool_release_pal(a0);
    }
    moby_scroll_glow_queue(a0);
}
