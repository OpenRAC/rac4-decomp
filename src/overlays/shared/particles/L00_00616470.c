/* cflags: @stackargs -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x12];
    s16 h32;
    u8 pad34[0x8C];
    vu0_q fC0[3];
} Moby;

typedef struct {
    Moby *moby;
    s32 joint;
    f32 f8;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    vu0_q f10;
} Anchor;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 color;
    u8 f8;
    u8 f9;
    u16 lifetime;
    f32 size;
    vu0_q f10;
    Anchor f20;
} Particle;

extern u8 *D_0027687C[];
extern s32 rand_below(s32);

void func_L00_00616470(Particle *particle, vu0_q *pos, Moby *moby, s32 color, f32 size, s32 joint, s32 texture, f32 f8, s32 lifetime, s32 a6, s32 a7, u8 spin, s32 flag, f32 growth) STACK_ARGS;

/* Sets up a glow particle at pos, or at that offset in the moby's frame when there is one, and keeps the offset to follow the moby with. */
void func_L00_00616470(Particle *particle, vu0_q *pos, Moby *moby, s32 color, f32 size, s32 joint, s32 texture, f32 f8, s32 lifetime, s32 a6, s32 a7, u8 spin, s32 flag, f32 growth) {
    Anchor *anchor;

    particle->f1 = 0;
    particle->color = color;
    particle->f9 = 0x44;
    particle->size = size;
    particle->f3 = 0x48;
    particle->f8 = rand_below(0xFF);
    particle->f2 = D_0027687C[0][texture];
    particle->lifetime = lifetime;
    anchor = &particle->f20;
    anchor->moby = moby;
    anchor->joint = joint;
    anchor->f8 = f8;
    anchor->fC = a6;
    anchor->fD = spin;
    particle->f20.f10 = *pos;
    particle->f20.f10 = vu0_set_w(particle->f20.f10, vu0_w_float(growth));
    if (texture == 0) {
        anchor->fE = 1;
    }
    anchor->fF = flag;
    if (moby != 0) {
        particle->f10 = moby->f10;
        particle->f10 = vu0_add_xyz(particle->f10, vu0_turn(anchor->f10, moby->fC0));
        particle->f9 = (a7 > 0 ? a7 >> 5 : moby->h32 >> 5) * 16 + 4;
    } else {
        particle->f10 = *pos;
    }
}
