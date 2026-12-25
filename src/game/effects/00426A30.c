/* cflags: -O2 -G16 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x2FE];
    s16 f2FE;
    u8 pad300[0x370 - 0x300];
    s32 f370;
    u8 pad374[0x658 - 0x374];
    f32 f658;
    u8 pad65C[0x1D0E - 0x65C];
    u8 f1D0E;
    u8 pad1D0F[0x23E0 - 0x1D0F];
    void *f23E0;
    u8 pad23E4[0x25CC - 0x23E4];
    s32 f25CC;
} Player;

typedef struct {
    s32 f0;
    s32 f4;
    void *f8;
    s32 fC;
    u8 pad10[0x10];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
} BeamVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u8 pad36[0xAC - 0x36];
    BeamVars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x1A0];
    s32 f1A0;
} Pad;

extern struct {
    Player *p;
} D_0021EDB8;
extern Pad *D_0021DDCC;
extern s32 D_0022121C;
typedef struct {
    s32 color;
    s32 f04;
    s16 f08;
    s16 f0A;
    u16 life;
} JetConfig;

/* The three kinds of sparks. */
JetConfig D_0021E6A0 = { 0xCFFF0000, 0xCF0000, -10, 40, 5 };
JetConfig D_0021E6B0 = { 0x6000FFFF, 0x80, -10, 40, 6 };
JetConfig D_0021E6C0 = { 0xEFFF7F4F, 0xFF0000, -20, 30, 4 };
extern s32 func_004908D0(s32, s32);
extern s32 timer_tick(void *);
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern vu0_q func_00477B90(f32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_jet_puff(void *, vu0_q *, vu0_q *, void *, s32);
extern void func_004263B0(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void func_004259F0(void *);

/* A vector that goes to a function by address. */
typedef struct {
    vu0_q q;
} Vector;

/* Puts three points at random offsets around a place. blank is read before it is set, as on the disc: only
   its w is left. */
static __inline__ void scatter_ends(vu0_q *place, vu0_q *a, vu0_q *b, vu0_q *c, f32 range)
{
    vu0_q blank;

    blank = vu0_set_w(blank, vu0_w_bits(0));
    *a = blank;
    *b = blank;
    *c = blank;
    func_00477B90(range);
    *a = func_00477B90(range);
    *b = func_00477B90(range);
    *c = func_00477B90(range);
    *a = vu0_add_xyz(*place, *a);
    *b = vu0_add_xyz(*place, *b);
    *c = vu0_add_xyz(*place, *c);
}

/* Runs the thruster effect of the player's pack: decides from the player's state whether it is
   on, grows it, throws sparks and smoke while on, and fades it out. vel and blank are read
   before they are set, as on the disc. */
void func_00426A30(Moby *moby)
{
    BeamVars *vars = moby->fAC;
    s32 thrusting = 0;
    vu0_q pos;
    vu0_q end0;
    vu0_q end1;
    vu0_q end2;
    Vector vel;
    void *target;
    vu0_q zw, zy;
    f32 kick;
    f32 drag;
    f32 spread;

    if (moby->f20 == 1 || moby->f20 == 3) {
        Player *player = D_0021EDB8.p;

        if ((u32)(player->f25CC - 0xB) < 4 ||
            (player->f25CC == 0x1B && player->f658 >= 6.0f && player->f658 <= 16.0f)) {
            if (!D_0021EDB8.p->f1D0E) {
                thrusting = 1;
            }
        }
        if (D_0021EDB8.p->f25CC == 0x84 && (D_0021DDCC->f1A0 & func_004908D0(0x40, 0))) {
            thrusting = 1;
        }
        if (D_0021EDB8.p->f25CC == 0x10) {
            if (D_0021EDB8.p->f370 < 0x2C) {
                thrusting = 1;
            }
        }
        if (D_0021EDB8.p->f25CC == 0x21) {
            if (D_0021EDB8.p->f370 < 0xF || (D_0021EDB8.p->f370 >= 0x22 && D_0021EDB8.p->f2FE != 0)) {
                thrusting = 1;
            }
        }
        if (D_0021EDB8.p->f25CC == 8) {
            thrusting = 1;
        }
        if (D_0021EDB8.p->f25CC == 0x84) {
            thrusting = 1;
        }
    }
    switch (moby->f20) {
    case 0:
        moby->f20 = 1;
        moby->f30 = 0xFF;
        moby->f10 = vu0_add_z(moby->f10, vu0_const_x(0x3F000000));
        moby->f34 |= 1;
        break;
    case 1:
        if (thrusting) {
            moby->f20 = 2;
            vars->f0 = 2;
            vars->f30 = 0.00625f;
            vars->f34 = 0.1f;
            vars->f38 = 0.025f;
            vars->f3C = 0.0125f;
            vars->f20 = 0.0f;
            vars->f24 = 0.0f;
            vars->f28 = 0.0f;
            vars->f2C = 0.0f;
        }
        break;
    case 2:
        vars->f20 += vars->f30;
        vars->f24 += vars->f34;
        vars->f28 += vars->f38;
        vars->f2C += vars->f3C;
        vars->f8 = D_0021EDB8.p->f23E0;
        if (timer_tick(vars)) {
            moby->f20 = 3;
            vars->f20 = 0.0125f;
            vars->f24 = 0.2f;
            vars->f28 = 0.05f;
            vars->fC = 0;
            vars->f2C = 0.025f;
        }
        break;
    case 3:
        vars->f8 = target = D_0021EDB8.p->f23E0;
        drag = 0.1f;
        zy = vu0_const_x(0);
        zw = vu0_w_bits(0);
        vel.q = vu0_set_x(vel.q, vu0_const_x(0));
        vel.q = vu0_set_y(vel.q, zy);
        vel.q = vu0_set_w(vel.q, zw);
        vel.q = vu0_set_z(vel.q, vu0_const_x(0));
        if (vars->f4) {
            moby_joint_world_position(target, 1, &pos);
        } else {
            moby_joint_world_position(target, 3, &pos);
        }
        spread = 0.025f;
        scatter_ends(&pos, &end0, &end1, &end2, spread);
        kick = -(rand_range(30.0f, 40.0f) * (1.0f / 60.0f)) * drag;
        vel.q = vu0_set_z(vel.q, vu0_float_x(kick));
        particle_spawn_jet_puff(moby, &end0, &vel.q, &D_0021E6A0, 1);
        kick = -(rand_range(30.0f, 40.0f) * (1.0f / 60.0f)) * drag;
        vel.q = vu0_set_z(vel.q, vu0_float_x(kick));
        particle_spawn_jet_puff(moby, &end1, &vel.q, &D_0021E6B0, 1);
        kick = -(rand_range(30.0f, 40.0f) * (1.0f / 60.0f)) * drag;
        vel.q = vu0_set_z(vel.q, vu0_float_x(kick));
        particle_spawn_jet_puff(moby, &end2, &vel.q, &D_0021E6C0, 1);
        if (!thrusting) {
            moby->f20 = 4;
            vars->f0 = 8;
            vars->f30 = 0.0015625f;
            vars->f34 = spread;
            vars->f38 = 0.00625f;
            vars->f3C = 0.003125f;
        } else {
            vars->f20 = 0.0125f;
            func_004263B0(moby);
        }
        break;
    case 4:
        if (timer_tick(vars)) {
            moby->f20 = 1;
        } else {
            vars->f20 -= vars->f30;
            vars->f24 -= vars->f34;
            vars->f28 -= vars->f38;
            vars->f2C -= vars->f3C;
            vars->f8 = D_0021EDB8.p->f23E0;
            callback_list_append(&D_0022121C, func_004259F0, moby);
        }
        break;
    }
}
