/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Vars {
    u8 pad0[0x21];
    u8 x21;
    u8 pad22;
    u8 timer;
    u8 pad24[0x20];
    s32 team;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    u128 pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    u128 mtx[3];
} Moby;

f32 blast_spin_forward = 0;
f32 blast_spin_backward = 0;
extern u8 D_003A4B10[];

extern s32 color_cycle_get(s32);
extern void func_L01_003E7E70(Moby *m, void *fx, s32 n, u128 *v, s32 a, s32 b, s32 c1, s32 c2, s32 d,
                              f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00454328(f32, f32);

/* Draws the blast of an explosive shot from the moby's axes, with a size and fade taken from its
   timer and colors by team, and advances two shared spin angles. */
void func_L01_003E80B0(Moby *moby) {
    u128 v[4];
    Vars *vars;
    s32 ramp_frames;
    f32 ramp;
    f32 scale;
    s32 color_a;
    s32 color_b;
    f32 k;
    u128 *mt;
    u128 *d;

    ramp_frames = 0x21;
    mt = moby->mtx;
    d = v;
    d[0] = mt[2];
    d[1] = mt[0];
    d[2] = mt[1];
    d[3] = moby->pos;
    vars = moby->vars;
    if (vars->timer <= ramp_frames) {
        ramp = (f32)vars->timer / (f32)ramp_frames;
    } else {
        ramp = 1.0f;
    }
    color_a = 0x597B98;
    color_b = 0x162A3C;
    scale = vars->timer / 33.0f;
    if (vars->team == 2) {
        color_a = color_b = color_cycle_get(0);
    }
    if (vars->x21 != 0) {
        func_L01_003E7E70(moby, D_003A4B10, 3, v, 0x45, 2, color_a, color_b, 0x10,
                          0.7f, 2.5f, scale, ramp, 5.0f, 1.25f, 1.75f);
    }
    k = 0.017453292f;
    blast_spin_forward = func_00454328(blast_spin_forward, func_00472EB8(1.0f, 2.0f) * k);
    blast_spin_backward = func_00454328(blast_spin_backward, func_00472EB8(-1.0f, -3.0f) * k);
}
