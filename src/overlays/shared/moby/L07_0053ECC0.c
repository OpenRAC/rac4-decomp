/* cflags: @stackargs -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"

typedef struct { f32 v[3]; } Vec3f;
typedef struct { u8 p0[0x10]; vu0_q f10; u8 p20[0x14]; u16 f34; u8 p36[0x8A]; vu0_q fC0[3]; vu0_q fF0; } Moby;
typedef struct {
    vu0_q f0; vu0_q f10; vu0_q f20; u8 p30[0x18];
    f32 f48[3]; f32 f54[3]; f32 f60[3]; f32 f6C[3]; f32 f78[3]; f32 f84[3]; f32 f90[3]; f32 f9C[3];
} Sway;
extern const Vec3f D_0021EB18;
extern const Vec3f D_0021EB28;
extern const Vec3f D_0021EB38;
extern const Vec3f D_0021EB48;
extern const Vec3f D_0021EB58;
extern const Vec3f D_0021EB68;
extern f32 rand_angle(void);

void func_L07_0053ECC0(Moby *moby, Sway *sway, vu0_q *pivot, vu0_q *angles, f32 *amp, f32 *rate, f32 *k48, f32 *k54, f32 *k6C, f32 *k60, f32 *k78) STACK_ARGS;

/* Initializes a swaying moby's pivot, rest angles and per-axis spring values, with defaults for null tables. */
void func_L07_0053ECC0(Moby *moby, Sway *sway, vu0_q *pivot, vu0_q *angles, f32 *amp, f32 *rate, f32 *k48, f32 *k54, f32 *k6C, f32 *k60, f32 *k78) {
    Vec3f stiffness, damping, gain, kick, limits, wamp, wrate;
    s32 i;
    stiffness = D_0021EB18;
    damping = D_0021EB28;
    gain = D_0021EB38;
    kick = D_0021EB48;
    limits = D_0021EB58;
    wamp = D_0021EB48;
    wrate = D_0021EB68;
    moby->f34 |= 0x100;
    if (pivot != 0) {
        sway->f0 = vu0_turn(*pivot, moby->fC0);
        sway->f0 = vu0_add_xyz(sway->f0, moby->f10);
        sway->f10 = *pivot;
    } else {
        sway->f0 = moby->f10;
    }
    if (angles != 0) {
        sway->f20 = *angles;
    } else {
        sway->f20 = moby->fF0;
    }
    if (amp == 0) amp = wamp.v;
    if (rate == 0) rate = wrate.v;
    if (k78 == 0) k78 = kick.v;
    if (k60 == 0) k60 = limits.v;
    if (k48 == 0) k48 = stiffness.v;
    if (k54 == 0) k54 = damping.v;
    if (k6C == 0) k6C = gain.v;
    for (i = 0; i < 3; i++) {
        sway->f78[i] = k78[i];
        sway->f48[i] = k48[i];
        sway->f60[i] = k60[i];
        sway->f54[i] = k54[i];
        sway->f6C[i] = k6C[i];
        sway->f84[i] = rand_angle();
        sway->f9C[i] = amp[i];
        sway->f90[i] = rate[i] * 0.017453292f * 0.016666668f;
    }
}
