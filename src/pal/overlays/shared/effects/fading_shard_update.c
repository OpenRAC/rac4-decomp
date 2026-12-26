/* cflags: -mvu0-use-vf0-vf3 */
/* C adapted from OpenRAC/rac3-decomp func_L01_003000F8. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x50];
    u32 color;
} Part;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x10];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    Part *part;
    u8 padB0[0x10];
    vu0_q axis;
} Moby;

extern s32 moby_debris_update(Moby *);
extern s32 rand_below_pal(s32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_delete_pal(Moby *);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern f32 D_L01_00222C8C;
extern vu0_q D_L01_002302E0;

/* Waits off screen or for a random chance, then fades and removes itself; meanwhile tints the
   object by how much its axis faces the camera, with a brief flash now and then. */
void fading_shard_update(Moby *moby) {
    vu0_q temp[1];
    Part *pvars = moby->part;
    f32 f;
    s32 c;
    u32 w;
    s32 h;
    u32 t;

    switch (moby->state) {
    case 0:
        if (moby_debris_update(moby) != 0 || (0.8f < D_L01_00222C8C && rand_below_pal(10) == 0)) {
            func_00474368(moby, 1, -1);
            moby->flags |= 0x2800;
        }
        break;
    case 1:
        moby_debris_update(moby);
        t = moby->alpha;
        if (t < 2) {
            moby_delete_pal(moby);
            return;
        }
        moby->alpha = t - 2;
        break;
    }
    {
        vu0_q one = vu0_ones(); temp[0] = vu0_sum_xyz(vu0_mul(moby->axis, D_L01_002302E0), one);
        f = __builtin_fabsf(vec_x(temp[0]));
    }
    f = f * (f * f * f * f);
    if (moby->timer != 0) {
        h = moby->timer;
        f = (f32)(10 - abs_asm(h - 10)) * 0.1f;
        moby->timer -= 1;
    } else if (rand_below_pal(45) == 0) {
        moby->timer = 20;
    }
    w = pvars->color;
    if ((w >> 24) != 0)
        f = f * 0.8f;
    c = color_mix_pal(w, -1, f);
    {
        s32 b = (c >> 16) & 255;
        moby_set_rgb_pal(moby, c & 255, (c >> 8) & 255, b);
    }
}
