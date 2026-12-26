/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* The square root of the x lane; the sum and the root stay on the stack. */
static __inline__ vu0_q root_x(vu0_q sum) {
    vu0_q root, saved[2];

    root = vu0_sqrt(sum, saved);
    return root;
}

extern vu0_q D_L00_0022CAC0[];
extern u8 *sound_defs;
extern char *sound_from_handle(s16);
extern s32 timer_tick_pal(s32 *);
extern s32 sound_def_play_level(s32, s32, void *, s32);
extern s32 rand_below_pal(s32);
extern void sound_stop_handle(s32);

/* Per-frame update of a spherical ambient sound: plays within the radius and stops it outside. */
void sound_sphere_ambient_update(u8 *self) {
    s32 *v = *(s32 **)(self + 8);
    s32 flags;
    f32 dist;
    if (v[5] == 0) return;
    if (v[0] < 0) return;
    {
        vu0_q pos = *(vu0_q *)(self + 0x40);
        vu0_q cam = D_L00_0022CAC0[0];
        vu0_q ones = vu0_ones();
        vu0_q d = cam;
        __asm__("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(pos));
        d = vu0_square(d);
        ones = vu0_sum_xyz(d, ones);
        d = root_x(ones);
        dist = vu0_read_x(d);
    }
    if (dist < *(f32 *)(self + 0xC)) {
        char *slot;
        s32 busy;
        flags = 0;
        if (sound_defs[v[0] * 32 + 0x18]) flags |= 4;
        busy = 0;
        slot = sound_from_handle(v[4]);
        if (slot && self == *(u8 **)(slot + 0x40)) busy = *(u8 *)(slot + 0x10) != 0;
        if (busy) return;
        if (!timer_tick_pal(v + 3)) return;
        v[4] = sound_def_play_level(v[0], flags, self, 0x400);
        if (v[2] > 0) v[3] = (s32)((v[1] + rand_below_pal(v[2] - v[1])) * 50.0f);
    } else if (*(f32 *)(self + 0xC) + 1.0f < dist) {
        char *slot = sound_from_handle(v[4]);
        if (slot && self == *(u8 **)(slot + 0x40) && *(u8 *)(slot + 0x10)) {
            sound_stop_handle(v[4]);
            v[4] = -1;
        }
    }
}
